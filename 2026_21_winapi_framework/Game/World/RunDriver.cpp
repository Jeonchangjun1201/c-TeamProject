#include "pch.h"
#include "Game/World/RunDriver.h"

RunDriver::RunDriver(HitResolver& resolver, Object& player)
	: m_resolver(resolver)
	, m_player(player)
{
}

void RunDriver::FixedUpdate(float)
{
	const Vec2 pos = m_player.GetPos();
	const Vec2 size = m_player.GetSize();
	const float limitX = WINDOW_WIDTH * 0.5f - size.x * 0.5f;
	const float limitY = WINDOW_HEIGHT * 0.5f - size.y * 0.5f;
	m_player.SetPos({ std::clamp(pos.x, -limitX, limitX), std::clamp(pos.y, -limitY, limitY) });
	m_resolver.Process();
}
