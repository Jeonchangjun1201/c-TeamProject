#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"
#include "Game/Data/MineralTable.h"

struct MineralCodexEntry
{
	uint8_t discovered = 0;
	uint32_t killCount = 0;
	float maxRadiusSeen = 0.f;
};

struct Progression
{
	int bestDepth = 0;
	bool coreCleared = false;

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalOreEarned = 0;
	int bestChainDepth = 0;
	int specialCoresCollected = 0;

	std::array<MineralCodexEntry, MINERAL_COUNT> mineralCodex{};

	void NoteSeen(MineralType type, float radius)
	{
		auto& e = mineralCodex[ToIndex(type)];
		e.discovered = 1;
		e.maxRadiusSeen = std::max(e.maxRadiusSeen, radius);
	}

	void NoteKill(MineralType type, float radius)
	{
		auto& e = mineralCodex[ToIndex(type)];
		e.discovered = 1;
		++e.killCount;
		e.maxRadiusSeen = std::max(e.maxRadiusSeen, radius);
		if (GetMineralDef(type).isSpecialCore)
			++specialCoresCollected;
	}
};
