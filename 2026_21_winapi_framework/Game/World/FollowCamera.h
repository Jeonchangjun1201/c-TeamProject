#pragma once
#include "Game/Common/ICamera.h"

class FollowCamera final : public ICamera
{
public:
	FollowCamera(float viewWidth, float viewHeight);

	void SnapTo(Vec2 worldPos);
	void Follow(Vec2 targetPos, Vec2 lookDir, float dt);

	Vec2 WorldToScreen(Vec2 worldPos) const override;
	Vec2 ScreenToWorld(Vec2 screenPos) const override;
	Vec2 GetPos() const override { return m_pos; }
	bool IsVisible(Vec2 worldPos, float margin = 48.f) const override;

private:
	Vec2 m_pos{};
	float m_halfW = 320.f;
	float m_halfH = 180.f;
};
