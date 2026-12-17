#pragma once
#include <functional>
#include <vector>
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
	void Sweep(Vec2 origin, int side, float reach);

	const StatSheet& m_stats;
	HitQueue& m_hitQueue;
	const MineralField& m_query;
	const FollowCamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	std::vector<MineralSample> m_targets;
	Vec2 m_flashOrigin{};
	float m_hitCooldown = 0.f;
	float m_flashRemaining = 0.f;
	int m_nextSide = 1;
	int m_flashSide = 1;
	HPEN m_bladePen = nullptr;
};
