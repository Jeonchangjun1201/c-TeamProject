#include "pch.h"
#include "Game/Domain/BladeStats.h"
#include "Game/World/OrbitBlades.h"

namespace
{
	constexpr float FlashTime = 0.19f;
}

OrbitBlades::OrbitBlades(const StatSheet& stats, HitQueue& hitQueue, const MineralField& query,
	const FollowCamera& camera, std::function<Vec2()> getAnchorPos)
	: m_stats(stats)
	, m_hitQueue(hitQueue)
	, m_query(query)
	, m_camera(camera)
	, m_getAnchorPos(std::move(getAnchorPos))
{
	SetZOrder(1);
	m_bladePen = ::CreatePen(PS_SOLID, 3, RGB(255, 210, 110));
}

OrbitBlades::~OrbitBlades()
{
	if (m_bladePen) ::DeleteObject(m_bladePen);
}

void OrbitBlades::FixedUpdate(float dt)
{
	if (dt <= 0.f)
		return;

	m_flashRemaining = std::max(0.f, m_flashRemaining - dt);
	m_hitCooldown -= dt;
	if (m_hitCooldown > 0.f)
		return;

	const int level = static_cast<int>(m_stats.Get(StatId::OrbitBladeCount));
	if (level <= 0)
		return;

	m_hitCooldown = BladeStats::HitInterval;
	m_flashRemaining = FlashTime;
	m_flashOrigin = m_getAnchorPos();
	m_flashSide = m_nextSide;
	m_nextSide = -m_nextSide;

	const float reach = BladeStats::Reach(level);
	Sweep(m_flashOrigin, m_flashSide, reach);
	if (BladeStats::SweepsBothSides(level))
		Sweep(m_flashOrigin, -m_flashSide, reach);
}

void OrbitBlades::Sweep(Vec2 origin, int side, float reach)
{
	const Vec2 direction{ static_cast<float>(side), 0.f };
	m_targets.clear();
	m_query.QueryRay(origin + direction * BladeStats::InnerReach, direction,
		reach - BladeStats::InnerReach, BladeStats::Width, m_targets);

	for (const auto& target : m_targets)
	{
		// Assign minerals to one side by their center, even when they overlap both sweeps.
		const int targetSide = target.pos.x >= origin.x ? 1 : -1;
		if (targetSide != side)
			continue;

		HitRequest request{};
		request.target = target.handle;
		request.pos = target.pos;
		request.damage = BladeStats::Damage(m_stats.Get(StatId::Damage));
		request.source = HitSource::Orbit;
		m_hitQueue.Push(request);
	}
}

void OrbitBlades::Render(HDC hdc)
{
	if (m_flashRemaining <= 0.f)
		return;

	const int level = static_cast<int>(m_stats.Get(StatId::OrbitBladeCount));
	const Vec2 center = m_camera.WorldToScreen(m_flashOrigin);
	const float reach = BladeStats::Reach(level);
	const float bend = 6.f + 9.f * (1.f - m_flashRemaining / FlashTime);
	auto previousPen = ::SelectObject(hdc, m_bladePen);
	auto drawSweep = [&](int side)
	{
		POINT path[] = {
			{ LONG(center.x + side * BladeStats::InnerReach), LONG(center.y) },
			{ LONG(center.x + side * reach * 0.30f), LONG(center.y - bend) },
			{ LONG(center.x + side * reach * 0.58f), LONG(center.y - bend * 0.4f) },
			{ LONG(center.x + side * reach * 0.84f), LONG(center.y + bend * 0.5f) },
			{ LONG(center.x + side * reach), LONG(center.y) }
		};
		::Polyline(hdc, path, static_cast<int>(std::size(path)));
	};

	drawSweep(m_flashSide);
	if (BladeStats::SweepsBothSides(level))
		drawSweep(-m_flashSide);
	::SelectObject(hdc, previousPen);
}
