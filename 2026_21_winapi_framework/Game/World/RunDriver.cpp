#include "pch.h"
#include <utility>
#include "Game/World/RunDriver.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"

RunDriver::RunDriver(Object& player, MineralField& field, HitQueue& hitQueue)
	: m_player(player)
	, m_field(field)
	, m_hitQueue(hitQueue)
{
}

void RunDriver::SetOnMineralBroken(std::function<void(const KillEvent&)> callback)
{
	m_onMineralBroken = std::move(callback);
}

void RunDriver::FixedUpdate(float)
{/*
	const Vec2 pos = m_player.GetPos();
	const Vec2 size = m_player.GetSize();
	const float limitX = WINDOW_WIDTH * 0.5f - size.x * 0.5f;
	const float limitY = WINDOW_HEIGHT * 0.5f - size.y * 0.5f;
	m_player.SetPos({ std::clamp(pos.x, -limitX, limitX), std::clamp(pos.y, -limitY, limitY) });*/

	HitRequest request{};
	while (m_hitQueue.TryPop(request))
	{
		const HitResult result = m_field.ApplyHit(request);
		if (result.kill.has_value() && m_onMineralBroken)
			m_onMineralBroken(*result.kill);
	}
}
