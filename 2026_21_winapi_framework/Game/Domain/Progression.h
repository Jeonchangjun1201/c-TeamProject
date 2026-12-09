#pragma once
#include <cstdint>

struct Progression
{
	int bestDepth = 0;

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalMoneyEarned = 0;
	int bestChainDepth = 0;
};
