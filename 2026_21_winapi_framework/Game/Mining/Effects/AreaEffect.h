#pragma once
#include <vector>
#include "Game/Mining/HitTypes.h"

class HitQueue;
class MineralField;
class StatSheet;
class FeatureSet;

class AreaEffect
{
public:
	void OnHit(
		const HitRequest& req,
		Vec2 hitPos,
		HitQueue& queue,
		const MineralField& query,
		const StatSheet& stats,
		const FeatureSet& features);

private:
	std::vector<MineralSample> m_scratch;
};
