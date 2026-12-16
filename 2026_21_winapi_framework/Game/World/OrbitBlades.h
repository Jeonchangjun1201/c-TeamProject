#pragma once
#include <functional>
#include "Object.h"
#include "Game/World/FollowCamera.h"
#include "Game/Domain/StatSheet.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"

class OrbitBlades final : public Object
{
public:
	OrbitBlades(
		const StatSheet& stats,
		HitQueue& hitQueue,
		const MineralField& query,
		const FollowCamera& camera,
		std::function<Vec2()> getAnchorPos);
	~OrbitBlades() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	const StatSheet& m_stats;
	HitQueue& m_hitQueue;
	const MineralField& m_query;
	const FollowCamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	float m_angle = 0.f;
	float m_hitCooldown = 0.f;
	HPEN m_bladePen = nullptr;
	HPEN m_orbitPen = nullptr;
	HBRUSH m_bladeBrush = nullptr;
};
