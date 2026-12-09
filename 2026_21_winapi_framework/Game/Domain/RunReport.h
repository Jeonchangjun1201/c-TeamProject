#pragma once
#include <cstdint>
#include "Game/Common/GameTypes.h"

struct RunReport
{
	float elapsedSeconds = 0.f;
	float maxDistance = 0.f;
	int mineralsBroken = 0;
	int maxChainDepth = 0;
	int64_t moneyEarned = 0;
};
