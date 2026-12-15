#include "pch.h"
#include "Game/World/Player.h"
#include "Rigidbody.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/World/ComboOverdrive.h"

Player::Player(
	const IStatReader& stats,
	const IFeatureFlags& features,
	IHitQueue& hitQueue,
	const IMineralQuery& query,
	const ICamera& camera,
	//const ComboOverdrive& overdrive,
	Signal<const KillEvent&>& onKill)
	: m_stats(stats)
	, m_features(features)
	, m_hitQueue(hitQueue)
	, m_query(query)
	, m_camera(camera)
	//, m_overdrive(overdrive)
	, m_rng(std::random_device{}())
{
	SetPos({ 0.f, 0.f });
	SetSize({ 18.f, 18.f });

	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(9.0f);
	m_rb->SetMaxVelocity({ 600.f, 600.f });

	m_bodyBrush = ::CreateSolidBrush(RGB(80, 225, 200));
	//m_overdriveBrush = ::CreateSolidBrush(RGB(255, 170, 65));
	m_dashBrush = ::CreateSolidBrush(RGB(145, 245, 255));
	m_beamPen = ::CreatePen(PS_SOLID, 2, RGB(255, 232, 125));
	//m_overdriveBeamPen = ::CreatePen(PS_SOLID, 3, RGB(255, 115, 70));
	m_laserPen = ::CreatePen(PS_SOLID, 3, RGB(120, 235, 255));
	m_rangePen = ::CreatePen(PS_DOT, 1, RGB(60, 82, 105));
	m_drillPen = ::CreatePen(PS_SOLID, 2, RGB(235, 245, 255));

	// Chain-dash reward: breaking minerals refunds dash cooldown
	m_killConn = onKill.Connect([this](const KillEvent&)
	{
		if (m_dashCooldown > 0.f)
			m_dashCooldown = std::max(0.f, m_dashCooldown - 0.14f);
	});
}

Player::~Player()
{
	if (m_bodyBrush) ::DeleteObject(m_bodyBrush);
	if (m_overdriveBrush) ::DeleteObject(m_overdriveBrush);
	if (m_dashBrush) ::DeleteObject(m_dashBrush);
	if (m_beamPen) ::DeleteObject(m_beamPen);
	if (m_overdriveBeamPen) ::DeleteObject(m_overdriveBeamPen);
	if (m_laserPen) ::DeleteObject(m_laserPen);
	if (m_rangePen) ::DeleteObject(m_rangePen);
	if (m_drillPen) ::DeleteObject(m_drillPen);
}

<<<<<<< Updated upstream
float Player::GetDashReadyRatio() const
{
	if (m_dashCooldown <= 0.f)
		return 1.f;
	return std::clamp(1.f - (m_dashCooldown / DASH_COOLDOWN), 0.f, 1.f);
=======
void Player::SetDepthGate(float maxDistance, const wchar_t* unlockHint)
{
	m_maxDepth = std::max(40.f, maxDistance);
	m_gateHint = unlockHint ? unlockHint : L"";
}

const wchar_t* Player::GetGateMessage() const
{
	if (m_gateFlash <= 0.f || m_gateHint.empty())
		return L"";
	return m_gateHint.c_str();
}

void Player::ClampToDepthGate()
{
	const float len = GetPos().Length();
	if (len <= m_maxDepth || len < 0.001f)
		return;
	SetPos(GetPos() * (m_maxDepth / len));
	if (m_rb)
		m_rb->SetVelocity(m_rb->GetVelocity() * 0.2f);
	m_gateFlash = 1.2f;
>>>>>>> Stashed changes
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
	m_drillSpin += dt * (IsDashing() ? 24.f : (/*m_overdrive.IsOverdrive() ? 16.f : */ 9.f));

	if (m_beamFlashTimer > 0.f)
		m_beamFlashTimer = std::max(0.f, m_beamFlashTimer - dt);
<<<<<<< Updated upstream

	for (auto& a : m_afterimages)
	{
		if (a.life > 0.f)
			a.life = std::max(0.f, a.life - dt);
	}
}

void Player::StartDash()
{
	m_dashDir = m_aimDir;
	m_dashTimer = DASH_DURATION;
	m_dashCooldown = DASH_COOLDOWN;
	m_dashHitCooldown = 0.f;
	m_rb->SetVelocity(m_dashDir * DASH_SPEED);
}

void Player::TickDash(float dt)
{
	m_dashTimer -= dt;
	m_rb->SetVelocity(m_dashDir * DASH_SPEED);

	// Leave trail afterimage
	m_afterimages[m_afterCursor] = Afterimage{ GetPos(), 0.18f };
	m_afterCursor = (m_afterCursor + 1) % m_afterimages.size();

	if (m_dashHitCooldown > 0.f)
		m_dashHitCooldown -= dt;

	if (m_dashHitCooldown <= 0.f)
	{
		m_dashHitCooldown = 0.04f;
		m_dashScratch.clear();
		m_query.QueryCircle(GetPos() + m_dashDir * 8.f, 24.f, m_dashScratch);
		const float dashDmg = m_stats.Get(StatId::Damage) * 2.2f; // * m_overdrive.GetDamageMultiplier();
		for (const auto& sample : m_dashScratch)
		{
			HitRequest req{};
			req.pos = sample.pos;
			req.target = sample.handle;
			req.damage = dashDmg;
			req.source = HitSource::Player;
			req.depth = 0;
			req.isCrit = true;
			m_hitQueue.Push(req);
		}
	}

	// Impact shockwave when dash ends
	if (m_dashTimer <= 0.f)
	{
		m_dashTimer = 0.f;
		m_dashScratch.clear();
		m_query.QueryCircle(GetPos(), 40.f, m_dashScratch);
		const float slamDmg = m_stats.Get(StatId::Damage) * 1.5f; //* m_overdrive.GetDamageMultiplier();
		for (const auto& sample : m_dashScratch)
		{
			HitRequest req{};
			req.pos = sample.pos;
			req.target = sample.handle;
			req.damage = slamDmg;
			req.source = HitSource::Area;
			req.depth = 0;
			m_hitQueue.Push(req);
		}
	}
=======
	if (m_gateFlash > 0.f)
		m_gateFlash = std::max(0.f, m_gateFlash - dt);

	ClampToDepthGate();
>>>>>>> Stashed changes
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
			req.damage = m_stats.Get(StatId::Damage) * 0.72f; //* m_overdrive.GetDamageMultiplier();
			req.source = HitSource::Player;
			req.depth = 0;
			m_hitQueue.Push(req);
		}
	}
}

void Player::FixedUpdate(float dt)
{
	if (m_dashCooldown > 0.f)
		m_dashCooldown = std::max(0.f, m_dashCooldown - dt);

	if ((GET_KEYDOWN(Key::RBUTTON) || GET_KEYDOWN(Key::LSHIFT)) && m_dashCooldown <= 0.f && !IsDashing())
	{
		StartDash();
	}

	if (IsDashing())
	{
		TickDash(dt);
		return;
	}

	Vec2 move{};
	if (GET_KEY(Key::W) || GET_KEY(Key::UP))    move.y -= 1.f;
	if (GET_KEY(Key::S) || GET_KEY(Key::DOWN))  move.y += 1.f;
	if (GET_KEY(Key::A) || GET_KEY(Key::LEFT))  move.x -= 1.f;
	if (GET_KEY(Key::D) || GET_KEY(Key::RIGHT)) move.x += 1.f;

	const float speed = m_stats.Get(StatId::MoveSpeed) * (/*m_overdrive.IsOverdrive() ? 1.2f :*/ 1.f);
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

	ClampToDepthGate();
}

void Player::TryFire()
{
	const float fireRate = std::max(0.5f, m_stats.Get(StatId::FireRate)); //* m_overdrive.GetFireRateMultiplier());
	const float range = m_stats.Get(StatId::Range);
	float damage = m_stats.Get(StatId::Damage); //* m_overdrive.GetDamageMultiplier();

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

<<<<<<< Updated upstream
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
=======
	m_beamEnd = origin + direction * shotRange;
	m_beamFlashTimer = laser ? 0.14f : 0.11f; // 타격 피드백이 보이게 조금 길게
	m_beamIsLaser = laser;
>>>>>>> Stashed changes
	m_fireCooldown = 1.f / fireRate;
}

void Player::Render(HDC hdc)
{
	const Vec2 sc = m_camera.WorldToScreen(GetPos());
	const float range = m_stats.Get(StatId::Range);

	// Dash afterimages
	for (const auto& a : m_afterimages)
	{
		if (a.life <= 0.f)
			continue;
		const Vec2 asc = m_camera.WorldToScreen(a.pos);
		const float r = 6.f * (a.life / 0.18f);
		HBRUSH oldB = (HBRUSH)::SelectObject(hdc, m_dashBrush);
		Utils::DrawEllipse(hdc, asc, { r * 2.f, r * 2.f });
		::SelectObject(hdc, oldB);
	}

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
		HPEN usePen = m_beamIsLaser ? m_laserPen : (/*m_overdrive.IsOverdrive() ? m_overdriveBeamPen :*/ m_beamPen);
		HPEN oldPen = (HPEN)::SelectObject(hdc, usePen);
		Utils::DrawLine(hdc, sc, m_camera.WorldToScreen(m_beamEnd));
		::SelectObject(hdc, oldPen);
	}

	// Player chassis (turns fiery gold in Overdrive, bright cyan in Dash)
	HBRUSH body = IsDashing() ? m_dashBrush : (/*m_overdrive.IsOverdrive() ? m_overdriveBrush :*/ m_bodyBrush);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, body);
	Utils::DrawEllipse(hdc, sc, GetSize());
	::SelectObject(hdc, oldBrush);

	// Rotating triangular drill nose
	const Vec2 perp{ -m_aimDir.y, m_aimDir.x };
	const float wobble = std::sin(m_drillSpin) * 1.5f;
	const Vec2 tip = sc + m_aimDir * (IsDashing() ? 20.f : 15.f);
	const Vec2 leftBase = sc + m_aimDir * 6.f + perp * (5.f + wobble);
	const Vec2 rightBase = sc + m_aimDir * 6.f - perp * (5.f - wobble);
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_drillPen);
	Utils::DrawLine(hdc, leftBase, tip);
	Utils::DrawLine(hdc, rightBase, tip);
	Utils::DrawLine(hdc, leftBase, rightBase);
	::SelectObject(hdc, oldPen);
}
