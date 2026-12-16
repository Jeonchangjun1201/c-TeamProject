#pragma once
#include <vector>
#include "Game/Mining/HitTypes.h"

class HitQueue;
class MineralField;
class StatSheet;
class FeatureSet;

class ResonanceEffect
{
public:
	void OnKill(
		const KillEvent& ev,
		HitQueue& queue,
		const MineralField& query,
		const StatSheet& stats,
		const FeatureSet& features);

private:
	std::vector<MineralSample> m_scratch;
};
