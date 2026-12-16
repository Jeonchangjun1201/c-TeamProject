#include "pch.h"
#include "Game/Domain/BladeStats.h"
#include "Game/World/OrbitBlades.h"

OrbitBlades::OrbitBlades(
	const StatSheet& stats,
	HitQueue& hitQueue,
	const MineralField& query,
	const FollowCamera& camera,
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

	const int blades = static_cast<int>(m_stats.Get(StatId::OrbitBladeCount));
	const float radius = 54.f;
	m_angle += DegToRad(BladeStats::Degrees(blades)) * dt;
	if (m_angle > 6.2831853f)
		m_angle -= 6.2831853f;

	if (m_hitCooldown > 0.f)
		m_hitCooldown -= dt;

	if (m_hitCooldown > 0.f)
		return;

	const float dmg = BladeStats::Damage(m_stats.Get(StatId::Damage));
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
	const int blades = static_cast<int>(m_stats.Get(StatId::OrbitBladeCount));
	const float radius = 54.f;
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
		for (int j = 1; j <= 5; ++j)
		{
			const Vec2 trail = scAnchor + Vec2::FromAngle(a - j * 0.095f) * radius;
			const float size = 7.f - j;
			Utils::DrawEllipse(hdc, trail, { size, size });
		}
		for (int j = 0; j < 3; ++j)
		{
			const float spin = 5.f * m_angle + j * 2.f * PI / 3.f;
			const Vec2 tip = sc + Vec2::FromAngle(spin) * 12.f;
			const Vec2 edge = sc + Vec2::FromAngle(spin + 0.85f) * 6.f;
			POINT points[] = { { LONG(sc.x), LONG(sc.y) }, { LONG(tip.x), LONG(tip.y) }, { LONG(edge.x), LONG(edge.y) } };
			::Polygon(hdc, points, 3);
		}
		Utils::DrawEllipse(hdc, sc, { 6.f, 6.f });
	}
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
