#include "pch.h"
#include "Game/World/OreRocket.h"
#include <algorithm>
#include <cmath>

OreRocket::OreRocket(
	const IStatReader& stats,
	IHitQueue& hitQueue,
	const IMineralQuery& query,
	const ICamera& camera,
	std::function<Vec2()> getAnchorPos)
	: m_stats(stats)
	, m_hitQueue(hitQueue)
	, m_query(query)
	, m_camera(camera)
	, m_getAnchorPos(std::move(getAnchorPos))
{
	m_pen = ::CreatePen(PS_SOLID, 2, RGB(255, 120, 90));
	m_brush = ::CreateSolidBrush(RGB(255, 90, 70));
	m_blastPen = ::CreatePen(PS_SOLID, 1, RGB(255, 180, 120));
	m_rockets.resize(4);
}

OreRocket::~OreRocket()
{
	if (m_pen) ::DeleteObject(m_pen);
	if (m_brush) ::DeleteObject(m_brush);
	if (m_blastPen) ::DeleteObject(m_blastPen);
}

void OreRocket::Detonate(const Vec2& pos)
{
	const float radius = std::max(28.f, m_stats.Get(StatId::AreaRadius) + 18.f);
	const float dmg = m_stats.Get(StatId::Damage)
		* (0.85f + m_stats.Get(StatId::AreaDamageRatio));
	m_scratch.clear();
	m_query.QueryCircle(pos, radius, m_scratch);
	for (const MineralSample& s : m_scratch)
	{
		HitRequest req{};
		req.pos = s.pos;
		req.target = s.handle;
		req.damage = dmg;
		req.source = HitSource::Rocket;
		m_hitQueue.Push(req);
	}
	m_blastPos = pos;
	m_blastRadius = radius;
	m_blastFlash = 0.28f;
}

void OreRocket::Launch()
{
	if (!m_getAnchorPos)
		return;

	const Vec2 origin = m_getAnchorPos();
	auto nearest = m_query.Nearest(origin, 220.f);
	if (!nearest)
		return;

	for (Rocket& r : m_rockets)
	{
		if (r.alive)
			continue;
		r.pos = origin;
		r.target = nearest->handle;
		Vec2 dir = (nearest->pos - origin);
		if (dir.LengthSquared() < 0.0001f)
			dir = { 0.f, -1.f };
		r.vel = dir.Normalized() * 260.f;
		r.life = 1.6f;
		r.alive = true;
		break;
	}
}

void OreRocket::FixedUpdate(float dt)
{
	if (m_blastFlash > 0.f)
		m_blastFlash -= dt;

	m_fireCd -= dt;
	if (m_fireCd <= 0.f)
	{
		m_fireCd = std::max(0.7f, 1.6f / std::max(0.5f, m_stats.Get(StatId::FireRate)));
		Launch();
	}

	for (Rocket& r : m_rockets)
	{
		if (!r.alive)
			continue;

		r.life -= dt;
		const auto sample = m_query.Get(r.target);
		if (sample.has_value())
		{
			Vec2 to = sample->pos - r.pos;
			const float dist = to.Length();
			if (dist < sample->radius + 6.f)
			{
				Detonate(sample->pos);
				r.alive = false;
				continue;
			}
			if (dist > 0.001f)
			{
				const Vec2 desired = to.Normalized() * 280.f;
				r.vel = r.vel * 0.82f + desired * 0.18f;
			}
		}
		else
		{
			const auto retarget = m_query.Nearest(r.pos, 80.f);
			if (retarget.has_value())
				r.target = retarget->handle;
			else if (r.life <= 0.f)
			{
				Detonate(r.pos);
				r.alive = false;
				continue;
			}
		}

		r.pos += r.vel * dt;
		if (r.life <= 0.f)
		{
			Detonate(r.pos);
			r.alive = false;
		}
	}

	if (m_getAnchorPos)
		SetPos(m_getAnchorPos());
}

void OreRocket::Render(HDC hdc)
{
	if (m_blastFlash > 0.f && m_camera.IsVisible(m_blastPos, m_blastRadius + 8.f))
	{
		const Vec2 sc = m_camera.WorldToScreen(m_blastPos);
		const float t = m_blastFlash / 0.28f;
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_blastPen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
		Utils::DrawEllipse(hdc, sc, { m_blastRadius * t, m_blastRadius * t });
		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
	}

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brush);
	for (const Rocket& r : m_rockets)
	{
		if (!r.alive || !m_camera.IsVisible(r.pos, 16.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(r.pos);
		Vec2 dir = r.vel;
		if (dir.LengthSquared() < 0.0001f)
			dir = { 0.f, -1.f };
		dir = dir.Normalized();
		POINT tri[3] = {
			{ static_cast<LONG>(sc.x + dir.x * 8.f), static_cast<LONG>(sc.y + dir.y * 8.f) },
			{ static_cast<LONG>(sc.x - dir.y * 4.f - dir.x * 4.f), static_cast<LONG>(sc.y + dir.x * 4.f - dir.y * 4.f) },
			{ static_cast<LONG>(sc.x + dir.y * 4.f - dir.x * 4.f), static_cast<LONG>(sc.y - dir.x * 4.f - dir.y * 4.f) }
		};
		::Polygon(hdc, tri, 3);
	}
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
