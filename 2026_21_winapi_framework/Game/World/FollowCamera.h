#pragma once
#include "Vec2.h"

class FollowCamera
{
public:
	FollowCamera(float viewWidth, float viewHeight);

	void SnapTo(Vec2 worldPos);

	Vec2 WorldToScreen(Vec2 worldPos) const;
	Vec2 ScreenToWorld(Vec2 screenPos) const;
	Vec2 GetPos() const { return m_pos; }
	bool IsVisible(Vec2 worldPos, float margin = 48.f) const;

private:
	Vec2 m_pos{};
	float m_halfW = 320.f;
	float m_halfH = 180.f;
};
