#pragma once
#include <cstdint>

struct Progression
{
	int bestDepth = 0;
	uint32_t visitedZones = 0;
	uint32_t coreMask = 0;

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalOreEarned = 0;
	int bestChainDepth = 0;
};
