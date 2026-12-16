#pragma once
#include <cstdint>

struct RunReport
{
	float maxDistance = 0.f;
	int mineralsBroken = 0;
	int maxChainDepth = 0;
	int64_t earned = 0;
	uint32_t newCores = 0;
	bool newRecord = false;
	uint32_t visitedZones = 0;
	bool completedCollection = false;
};
