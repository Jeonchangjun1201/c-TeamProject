#include "pch.h"
#include "Game/World/OrbitBlades.h"

OrbitBlades::OrbitBlades(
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
	SetZOrder(1);
	m_bladePen = ::CreatePen(PS_SOLID, 2, RGB(255, 230, 140));
	m_bladeBrush = ::CreateSolidBrush(RGB(255, 210, 90));
	m_orbitPen = ::CreatePen(PS_DOT, 1, RGB(180, 150, 60));
}

OrbitBlades::~OrbitBlades()
{
	if (m_bladePen) ::DeleteObject(m_bladePen);
	if (m_bladeBrush) ::DeleteObject(m_bladeBrush);
	if (m_orbitPen) ::DeleteObject(m_orbitPen);
}

void OrbitBlades::FixedUpdate(float dt)
{
	if (!m_getAnchorPos)
		return;

	const Vec2 anchor = m_getAnchorPos();
	SetPos(anchor);

	const int blades = std::max(1, static_cast<int>(m_stats.Get(StatId::OrbitBladeCount)));
	const float radius = std::max(24.f, m_stats.Get(StatId::OrbitRadius));
	m_angle += DegToRad(240.f) * dt;
	if (m_angle > 6.2831853f)
		m_angle -= 6.2831853f;

	if (m_hitCooldown > 0.f)
		m_hitCooldown -= dt;

	if (m_hitCooldown > 0.f)
		return;

	const float dmg = m_stats.Get(StatId::Damage) * 0.48f;
	bool hitAny = false;
	for (int i = 0; i < blades; ++i)
	{
		const float a = m_angle + (6.2831853f * static_cast<float>(i) / static_cast<float>(blades));
		const Vec2 bladePos = anchor + Vec2::FromAngle(a) * radius;
		auto nearest = m_query.Nearest(bladePos, 12.f);
		if (!nearest)
			continue;

		HitRequest req{};
		req.pos = nearest->pos;
		req.target = nearest->handle;
		req.damage = dmg;
		req.source = HitSource::Orbit;
		m_hitQueue.Push(req);
		hitAny = true;
	}
	if (hitAny)
		m_hitCooldown = 0.08f;
}

void OrbitBlades::Render(HDC hdc)
{
	if (!m_getAnchorPos)
		return;

	const Vec2 anchor = m_getAnchorPos();
	const int blades = std::max(1, static_cast<int>(m_stats.Get(StatId::OrbitBladeCount)));
	const float radius = std::max(24.f, m_stats.Get(StatId::OrbitRadius));
	const Vec2 scAnchor = m_camera.WorldToScreen(anchor);

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_orbitPen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
	Utils::DrawEllipse(hdc, scAnchor, { radius * 2.f, radius * 2.f });
	::SelectObject(hdc, m_bladePen);
	::SelectObject(hdc, m_bladeBrush);

	for (int i = 0; i < blades; ++i)
	{
		const float a = m_angle + (6.2831853f * static_cast<float>(i) / static_cast<float>(blades));
		const Vec2 world = anchor + Vec2::FromAngle(a) * radius;
		if (!m_camera.IsVisible(world, 20.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(world);
		const Vec2 tip = sc + Vec2::FromAngle(a) * 10.f;
		const Vec2 perp{ -std::sin(a), std::cos(a) };
		Utils::DrawLine(hdc, tip, sc + perp * 5.f);
		Utils::DrawLine(hdc, tip, sc - perp * 5.f);
		Utils::DrawEllipse(hdc, sc, { 9.f, 9.f });
	}
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
