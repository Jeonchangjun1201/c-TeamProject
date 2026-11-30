#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"

constexpr uint32_t SAVE_DATA_MAGIC = 0x4342524B; // 'CBRK'
constexpr uint32_t SAVE_DATA_VERSION = 1;
constexpr size_t MAX_UPGRADE_SLOTS = 32;

struct SaveData
{
	uint32_t magic = SAVE_DATA_MAGIC;
	uint32_t version = SAVE_DATA_VERSION;

	std::array<int32_t, MAX_UPGRADE_SLOTS> upgradeLevels{};
	std::array<int64_t, ToIndex(Currency::Count)> wallet{};

	int32_t unlockedStage = 1;
	int32_t selectedStage = 1;
	float coreHpRemaining = 0.f;
	uint8_t coreCleared = 0;
	uint8_t reserved[3]{};

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalOreEarned = 0;
	int32_t bestChainDepth = 0;
	int32_t reserved2 = 0;
};
