#include "pch.h"
#include "Game/World/Drone.h"

Drone::Drone(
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
	SetSize({ 9.f, 9.f });
	m_bodyBrush = ::CreateSolidBrush(RGB(255, 195, 70));
	m_beamPen = ::CreatePen(PS_SOLID, 1, RGB(255, 220, 110));
}

Drone::~Drone()
{
	if (m_bodyBrush) ::DeleteObject(m_bodyBrush);
	if (m_beamPen) ::DeleteObject(m_beamPen);
}

void Drone::FixedUpdate(float dt)
{
	Vec2 pos = GetPos();
	const float speed = m_stats.Get(StatId::DroneSpeed);

	// Keep drones following player as player tunnels across infinite map
	if (m_getAnchorPos)
	{
		const Vec2 anchor = m_getAnchorPos();
		const Vec2 toAnchor = anchor - pos;
		if (toAnchor.LengthSquared() > 220.f * 220.f)
		{
			pos += toAnchor.Normalized() * (speed * 2.1f * dt);
			SetPos(pos);
			return;
		}
	}

	const float dmg = m_stats.Get(StatId::Damage) * m_stats.Get(StatId::DroneDamageRatio);
	const float fireRate = std::max(1.f, m_stats.Get(StatId::FireRate) * 0.7f);
	MineralHandle focusedCore{};
	const auto core = m_query.Get(m_query.GetFocusedCore());
	if (core && (core->pos - (m_getAnchorPos ? m_getAnchorPos() : pos)).LengthSquared() <= 180.f * 180.f)
		focusedCore = core->handle;
	m_brain.Tick(dt, pos, speed, 42.f, fireRate, dmg, focusedCore, m_hitQueue, m_query);
	SetPos(pos);
}

void Drone::Render(HDC hdc)
{
	const Vec2 pos = GetPos();
	if (!m_camera.IsVisible(pos, 24.f))
		return;

	const Vec2 sc = m_camera.WorldToScreen(pos);
	if (m_brain.IsBeaming())
	{
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_beamPen);
		Utils::DrawLine(hdc, sc, m_camera.WorldToScreen(m_brain.GetBeamTarget()));
		::SelectObject(hdc, oldPen);
	}
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_bodyBrush);
	Utils::DrawRect(hdc, sc, GetSize());
	::SelectObject(hdc, oldBrush);
}
