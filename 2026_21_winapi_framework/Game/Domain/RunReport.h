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
	float coreHpAfter = 0.f;
	bool coreBroken = false;
};
