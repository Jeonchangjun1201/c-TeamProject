#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"

struct RunReport
{
	float elapsedSeconds = 0.f;
	float maxDistance = 0.f;
	int mineralsBroken = 0;
	int maxChainDepth = 0;
	std::array<int64_t, ToIndex(Currency::Count)> earned{};
	bool coreBroken = false;
	uint32_t newCores = 0;
	bool newRecord = false;
	uint32_t visitedZones = 0;
	bool completedCollection = false;
};
