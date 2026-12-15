#include "pch.h"
#include "Game/World/BoomerangWeapon.h"
#include <algorithm>
#include <cmath>

BoomerangWeapon::BoomerangWeapon(
	const IStatReader& stats,
	IHitQueue& hitQueue,
	const IMineralQuery& query,
	const ICamera& camera,
	std::function<Vec2()> getAnchorPos,
	std::function<Vec2()> getAimDir)
	: m_stats(stats)
	, m_hitQueue(hitQueue)
	, m_query(query)
	, m_camera(camera)
	, m_getAnchorPos(std::move(getAnchorPos))
	, m_getAimDir(std::move(getAimDir))
{
	m_pen = ::CreatePen(PS_SOLID, 2, RGB(255, 210, 90));
	m_brush = ::CreateSolidBrush(RGB(255, 190, 70));
	m_booms.resize(6);
}

BoomerangWeapon::~BoomerangWeapon()
{
	if (m_pen) ::DeleteObject(m_pen);
	if (m_brush) ::DeleteObject(m_brush);
}

void BoomerangWeapon::HitNear(Boom& b, float dmg)
{
	b.hitCd = 0.08f;
	m_scratch.clear();
	m_query.QueryCircle(b.pos, 12.f, m_scratch);
	for (const MineralSample& s : m_scratch)
	{
		HitRequest req{};
		req.pos = s.pos;
		req.target = s.handle;
		req.damage = dmg;
		req.source = HitSource::Boomerang;
		m_hitQueue.Push(req);
	}
}

void BoomerangWeapon::Launch()
{
	if (!m_getAnchorPos || !m_getAimDir)
		return;

	const int count = std::max(1, static_cast<int>(m_stats.Get(StatId::ProjectileCount)));
	Vec2 aim = m_getAimDir();
	if (aim.LengthSquared() < 0.0001f)
		aim = { 0.f, -1.f };
	aim = aim.Normalized();

	int launched = 0;
	for (Boom& b : m_booms)
	{
		if (b.alive)
			continue;
		const float spread = (count == 1) ? 0.f
			: (-0.25f + 0.5f * static_cast<float>(launched) / static_cast<float>(count - 1));
		const float c = std::cos(spread);
		const float s = std::sin(spread);
		b.pos = m_getAnchorPos();
		b.dir = { aim.x * c - aim.y * s, aim.x * s + aim.y * c };
		b.travel = 0.f;
		b.maxDist = 95.f + m_stats.Get(StatId::Range) * 0.15f;
		b.returning = false;
		b.hitCd = 0.f;
		b.alive = true;
		if (++launched >= count)
			break;
	}
}

void BoomerangWeapon::FixedUpdate(float dt)
{
	m_fireCd -= dt;
	if (m_fireCd <= 0.f)
	{
		m_fireCd = std::max(0.45f, 1.1f / std::max(0.5f, m_stats.Get(StatId::FireRate)));
		Launch();
	}

	const float speed = 220.f;
	const float dmg = m_stats.Get(StatId::Damage) * 0.7f;
	const Vec2 anchor = m_getAnchorPos ? m_getAnchorPos() : Vec2{};

	for (Boom& b : m_booms)
	{
		if (!b.alive)
			continue;

		b.hitCd -= dt;
		if (!b.returning)
		{
			b.pos += b.dir * (speed * dt);
			b.travel += speed * dt;
			if (b.travel >= b.maxDist)
				b.returning = true;
		}
		else
		{
			Vec2 to = anchor - b.pos;
			const float dist = to.Length();
			if (dist < 10.f)
			{
				b.alive = false;
				continue;
			}
			b.dir = to.Normalized();
			b.pos += b.dir * (speed * 1.15f * dt);
		}

		if (b.hitCd <= 0.f)
			HitNear(b, dmg);
	}

	if (m_getAnchorPos)
		SetPos(m_getAnchorPos());
}

void BoomerangWeapon::Render(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brush);
	for (const Boom& b : m_booms)
	{
		if (!b.alive || !m_camera.IsVisible(b.pos, 16.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(b.pos);
		POINT tri[3] = {
			{ static_cast<LONG>(sc.x + b.dir.x * 7.f), static_cast<LONG>(sc.y + b.dir.y * 7.f) },
			{ static_cast<LONG>(sc.x - b.dir.y * 5.f - b.dir.x * 3.f), static_cast<LONG>(sc.y + b.dir.x * 5.f - b.dir.y * 3.f) },
			{ static_cast<LONG>(sc.x + b.dir.y * 5.f - b.dir.x * 3.f), static_cast<LONG>(sc.y - b.dir.x * 5.f - b.dir.y * 3.f) }
		};
		::Polygon(hdc, tri, 3);
	}
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
