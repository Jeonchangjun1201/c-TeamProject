#pragma once
#include <functional>
#include "Object.h"
#include "Game/World/FollowCamera.h"
#include "Game/Domain/StatSheet.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"
#include "Game/World/DroneBrain.h"

class Drone final : public Object
{
public:
	Drone(
		const StatSheet& stats,
		HitQueue& hitQueue,
		const MineralField& query,
		const FollowCamera& camera,
		std::function<Vec2()> getAnchorPos);
	~Drone() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	const StatSheet& m_stats;
	HitQueue& m_hitQueue;
	const MineralField& m_query;
	const FollowCamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	DroneBrain m_brain;

	HBRUSH m_bodyBrush = nullptr;
	HPEN m_beamPen = nullptr;
};
