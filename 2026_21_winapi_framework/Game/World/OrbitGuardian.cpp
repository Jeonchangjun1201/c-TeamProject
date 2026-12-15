#include "pch.h"
#include "Game/World/OrbitGuardian.h"
#include <algorithm>
#include <cmath>

OrbitGuardian::OrbitGuardian(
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
	SetSize({ 6.f, 6.f });
	m_pen = ::CreatePen(PS_SOLID, 2, RGB(160, 220, 255));
	m_brush = ::CreateSolidBrush(RGB(120, 200, 255));
}

OrbitGuardian::~OrbitGuardian()
{
	if (m_pen) ::DeleteObject(m_pen);
	if (m_brush) ::DeleteObject(m_brush);
}

void OrbitGuardian::FixedUpdate(float dt)
{
	if (!m_getAnchorPos)
		return;

	const Vec2 anchor = m_getAnchorPos();
	SetPos(anchor);

	const int blades = std::max(1, static_cast<int>(m_stats.Get(StatId::OrbitCount)));
	const float radius = std::max(20.f, m_stats.Get(StatId::OrbitRadius));
	m_angle += 3.4f * dt;
	if (m_angle > 6.2831853f)
		m_angle -= 6.2831853f;

	m_bladePos.resize(static_cast<size_t>(blades));
	for (int i = 0; i < blades; ++i)
	{
		const float a = m_angle + (6.2831853f * static_cast<float>(i) / static_cast<float>(blades));
		m_bladePos[static_cast<size_t>(i)] = {
			anchor.x + std::cos(a) * radius,
			anchor.y + std::sin(a) * radius
		};
	}

	m_hitCooldown -= dt;
	if (m_hitCooldown > 0.f)
		return;
	m_hitCooldown = 0.12f;

	const float dmg = m_stats.Get(StatId::Damage) * 0.55f;
	for (const Vec2& blade : m_bladePos)
	{
		m_scratch.clear();
		m_query.QueryCircle(blade, 10.f, m_scratch);
		for (const MineralSample& s : m_scratch)
		{
			HitRequest req{};
			req.pos = s.pos;
			req.target = s.handle;
			req.damage = dmg;
			req.source = HitSource::Orbit;
			m_hitQueue.Push(req);
		}
	}
}

void OrbitGuardian::Render(HDC hdc)
{
	if (m_bladePos.empty())
		return;

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brush);
	for (const Vec2& blade : m_bladePos)
	{
		if (!m_camera.IsVisible(blade, 16.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(blade);
		Utils::DrawEllipse(hdc, sc, { 5.f, 5.f });
	}
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
