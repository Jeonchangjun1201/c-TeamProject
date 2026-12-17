#include "pch.h"
#include "Game/World/DroneBrain.h"

void DroneBrain::Tick(
	float dt,
	Vec2& pos,
	float speed,
	float mineRange,
	float fireRate,
	float damage,
	MineralHandle focusedCore,
	HitQueue& hitQueue,
	const MineralField& query)
{
	if (m_fireCooldown > 0.f)
		m_fireCooldown -= dt;
	if (m_beamTimer > 0.f)
		m_beamTimer = std::max(0.f, m_beamTimer - dt);

	if (focusedCore != m_focus)
	{
		m_focus = focusedCore;
		m_target = focusedCore;
		m_state = m_target.IsValid() ? DroneState::Seek : DroneState::Idle;
	}
	auto currentTarget = m_target.IsValid() ? query.Get(m_target) : std::nullopt;
	if (!currentTarget.has_value())
	{
		m_target = MineralHandle{};
		m_state = DroneState::Idle;
	}

	switch (m_state)
	{
	case DroneState::Idle:
	{
		auto found = query.Nearest(pos, 450.f);
		if (found.has_value())
		{
			m_target = found->handle;
			m_state = DroneState::Seek;
		}
		break;
	}
	case DroneState::Seek:
	{
		const Vec2 toTarget = currentTarget->pos - pos;
		const float dist = toTarget.Length();
		const float stopDist = mineRange + currentTarget->radius * 0.5f;
		if (dist <= stopDist)
		{
			m_state = DroneState::Mine;
		}
		else if (dist > FLT_EPSILON)
		{
			const float step = std::min(dist - stopDist * 0.8f, speed * dt);
			pos += toTarget.Normalized() * std::max(0.f, step);
		}
		break;
	}
	case DroneState::Mine:
	{
		const float dist = (currentTarget->pos - pos).Length();
		if (dist > mineRange + currentTarget->radius + 8.f)
		{
			m_state = DroneState::Seek;
			break;
		}
		if (m_fireCooldown <= 0.f)
		{
			HitRequest req{};
			req.pos = currentTarget->pos;
			req.target = currentTarget->handle;
			req.damage = damage * (m_focus.IsValid() && m_target == m_focus ? 3.f : 1.f);
			req.source = HitSource::Drone;
			req.depth = 0;
			hitQueue.Push(req);

			m_beamTarget = currentTarget->pos;
			m_beamTimer = 0.08f;
			m_fireCooldown = 1.f / std::max(0.5f, fireRate);
		}
		break;
	}
	}
}
