#include "pch.h"
#include "Game/World/FollowCamera.h"

FollowCamera::FollowCamera(float viewWidth, float viewHeight)
	: m_halfW(viewWidth * 0.5f)
	, m_halfH(viewHeight * 0.5f)
{
}

void FollowCamera::SnapTo(Vec2 worldPos)
{
	m_pos = worldPos;
}

Vec2 FollowCamera::WorldToScreen(Vec2 worldPos) const
{
	return { worldPos.x - m_pos.x + m_halfW, worldPos.y - m_pos.y + m_halfH };
}

Vec2 FollowCamera::ScreenToWorld(Vec2 screenPos) const
{
	return { screenPos.x - m_halfW + m_pos.x, screenPos.y - m_halfH + m_pos.y };
}

bool FollowCamera::IsVisible(Vec2 worldPos, float margin) const
{
	return std::fabs(worldPos.x - m_pos.x) <= (m_halfW + margin)
		&& std::fabs(worldPos.y - m_pos.y) <= (m_halfH + margin);
}
