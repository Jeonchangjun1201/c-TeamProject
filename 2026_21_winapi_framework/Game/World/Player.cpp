#include "pch.h"
#include "Game/World/Player.h"
#include "Rigidbody.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"

Player::Player(
	const IStatReader& stats,
	const IFeatureFlags& features,
	IHitQueue& hitQueue,
	const IMineralQuery& query,
	const ICamera& camera)
	: m_stats(stats)
	, m_features(features)
	, m_hitQueue(hitQueue)
	, m_query(query)
	, m_camera(camera)
	, m_rng(std::random_device{}())
{
	SetPos({ 0.f, 0.f });
	SetSize({ 18.f, 18.f });

	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(9.0f);
	m_rb->SetMaxVelocity({ 600.f, 600.f });

	m_bodyBrush = ::CreateSolidBrush(RGB(80, 225, 200));
	m_beamPen = ::CreatePen(PS_SOLID, 2, RGB(255, 232, 125));
	m_laserPen = ::CreatePen(PS_SOLID, 3, RGB(120, 235, 255));
	m_rangePen = ::CreatePen(PS_DOT, 1, RGB(60, 82, 105));
	m_drillPen = ::CreatePen(PS_SOLID, 2, RGB(235, 245, 255));
}

Player::~Player()
{
	if (m_bodyBrush) ::DeleteObject(m_bodyBrush);
	if (m_beamPen) ::DeleteObject(m_beamPen);
	if (m_laserPen) ::DeleteObject(m_laserPen);
	if (m_rangePen) ::DeleteObject(m_rangePen);
	if (m_drillPen) ::DeleteObject(m_drillPen);
}

void Player::Update()
{
	const Vec2 mouseWorld = m_camera.ScreenToWorld(Input::GetMousePos());
	const Vec2 toMouse = mouseWorld - GetPos();
	if (toMouse.LengthSquared() > 1.f)
	{
		m_aimDir = toMouse.Normalized();
		SetAngle(RadToDeg(m_aimDir.Angle()));
	}

	const float dt = fDT;
	m_drillSpin += dt * 9.f;

	if (m_beamFlashTimer > 0.f)
		m_beamFlashTimer = std::max(0.f, m_beamFlashTimer - dt);
}

void Player::TickContactDrill(float dt)
{
	if (m_contactDrillCooldown > 0.f)
		m_contactDrillCooldown -= dt;

	const PushOutResult contact = m_query.ResolveBodyContact(GetPos(), 9.5f);
	if (contact.collided)
	{
		// Soft solid tunneling resistance
		SetPos(GetPos() + contact.correction * 0.85f);

		if (contact.closestHit.IsValid() && m_contactDrillCooldown <= 0.f)
		{
			m_contactDrillCooldown = 0.085f;
			HitRequest req{};
			req.pos = contact.hitPos;
			req.target = contact.closestHit;
			req.damage = m_stats.Get(StatId::Damage) * 0.72f;
			req.source = HitSource::Player;
			req.depth = 0;
			m_hitQueue.Push(req);
		}
	}
}

void Player::FixedUpdate(float dt)
{
	Vec2 move{};
	if (GET_KEY(Key::W) || GET_KEY(Key::UP))    move.y -= 1.f;
	if (GET_KEY(Key::S) || GET_KEY(Key::DOWN))  move.y += 1.f;
	if (GET_KEY(Key::A) || GET_KEY(Key::LEFT))  move.x -= 1.f;
	if (GET_KEY(Key::D) || GET_KEY(Key::RIGHT)) move.x += 1.f;

	const float speed = m_stats.Get(StatId::MoveSpeed);
	if (move.LengthSquared() > 0.f)
	{
		m_rb->SetVelocity(move.Normalized() * speed);
	}

	TickContactDrill(dt);

	if (m_fireCooldown > 0.f)
		m_fireCooldown -= dt;

	const bool wantFire = GET_KEY(Key::LBUTTON) || GET_KEY(Key::SPACE);
	if (wantFire && m_fireCooldown <= 0.f)
	{
		TryFire();
	}
}

void Player::TryFire()
{
	const float fireRate = std::max(0.5f, m_stats.Get(StatId::FireRate));
	const float range = m_stats.Get(StatId::Range);
	float damage = m_stats.Get(StatId::Damage);

	std::uniform_real_distribution<float> roll(0.f, 1.f);
	const bool isCrit = roll(m_rng) < m_stats.Get(StatId::CritChance);
	if (isCrit)
		damage *= m_stats.Get(StatId::CritMultiplier);

	const Vec2 origin = GetPos();
	if (m_features.Has(FeatureId::LaserBeam))
	{
		const int hits = m_laser.Fire(origin, m_aimDir, range * 1.45f, 8.f, damage * 0.85f, isCrit, m_hitQueue, m_query);
		if (hits > 0 || GET_KEY(Key::LBUTTON))
		{
			m_beamEnd = origin + m_aimDir * (range * 1.45f);
			m_beamFlashTimer = 0.08f;
			m_beamIsLaser = true;
			m_fireCooldown = 1.f / fireRate;
		}
		return;
	}

	const Vec2 mouseWorld = m_camera.ScreenToWorld(Input::GetMousePos());
	std::optional<MineralSample> target;
	auto nearMouse = m_query.Nearest(mouseWorld, 36.f);
	if (nearMouse.has_value() && (nearMouse->pos - origin).Length() <= range + nearMouse->radius)
	{
		target = nearMouse;
	}
	else
	{
		target = m_query.Nearest(origin, range);
	}

	if (!target.has_value())
		return;

	HitRequest req{};
	req.pos = target->pos;
	req.target = target->handle;
	req.damage = damage;
	req.source = HitSource::Player;
	req.depth = 0;
	req.isCrit = isCrit;
	m_hitQueue.Push(req);

	m_beamEnd = target->pos;
	m_beamFlashTimer = 0.06f;
	m_beamIsLaser = false;
	m_fireCooldown = 1.f / fireRate;
}

void Player::Render(HDC hdc)
{
	const Vec2 sc = m_camera.WorldToScreen(GetPos());
	const float range = m_stats.Get(StatId::Range);

	// Range ring
	{
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_rangePen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
		Utils::DrawEllipse(hdc, sc, { range * 2.f, range * 2.f });
		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
	}

	// Active mining beam
	if (m_beamFlashTimer > 0.f)
	{
		HPEN usePen = m_beamIsLaser ? m_laserPen : m_beamPen;
		HPEN oldPen = (HPEN)::SelectObject(hdc, usePen);
		Utils::DrawLine(hdc, sc, m_camera.WorldToScreen(m_beamEnd));
		::SelectObject(hdc, oldPen);
	}

	// Player chassis
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_bodyBrush);
	Utils::DrawEllipse(hdc, sc, GetSize());
	::SelectObject(hdc, oldBrush);

	// Rotating triangular drill nose
	const Vec2 perp{ -m_aimDir.y, m_aimDir.x };
	const float wobble = std::sin(m_drillSpin) * 1.5f;
	const Vec2 tip = sc + m_aimDir * 15.f;
	const Vec2 leftBase = sc + m_aimDir * 6.f + perp * (5.f + wobble);
	const Vec2 rightBase = sc + m_aimDir * 6.f - perp * (5.f - wobble);
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_drillPen);
	Utils::DrawLine(hdc, leftBase, tip);
	Utils::DrawLine(hdc, rightBase, tip);
	Utils::DrawLine(hdc, leftBase, rightBase);
	::SelectObject(hdc, oldPen);
}
