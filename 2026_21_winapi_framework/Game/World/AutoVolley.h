#pragma once
#include <array>
#include <functional>
#include "Object.h"
#include "Game/World/FollowCamera.h"
#include "Game/Domain/StatSheet.h"
#include "Game/Domain/FeatureSet.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"

class AutoVolley final : public Object
{
public:
	AutoVolley(const StatSheet& stats, const FeatureSet& features, HitQueue& queue,
		const MineralField& query, const FollowCamera& camera, std::function<Vec2()> anchor);
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	struct Drill
	{
		Vec2 pos{}, dir{};
		MineralHandle previous{};
		int hits = 0;
		float life = 0.f;
	};
	void Launch(Vec2 origin);
	void Discharge(Vec2 origin);
	const StatSheet& m_stats;
	const FeatureSet& m_features;
	HitQueue& m_queue;
	const MineralField& m_query;
	const FollowCamera& m_camera;
	std::function<Vec2()> m_anchor;
	std::array<Drill, 12> m_drills{};
	std::vector<Vec2> m_arc;
	std::vector<MineralSample> m_candidates;
	float m_reload = 0.15f;
	float m_charge = 0.55f;
	float m_flash = 0.f;
};
