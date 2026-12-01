#pragma once
#include <cstdint>

struct Progression
{
	int bestDepth = 0;
	bool coreCleared = false;

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalOreEarned = 0;
	int bestChainDepth = 0;
};
