#pragma once
#include <array>
#include <cstdint>
<<<<<<< Updated upstream
#include "Game/Common/GameTypes.h"

constexpr uint32_t SAVE_DATA_MAGIC = 0x4342524B; // 'CBRK'
constexpr uint32_t SAVE_DATA_VERSION = 2;
=======
#include <cstddef>
#include "Game/Common/GameTypes.h"

constexpr uint32_t SAVE_DATA_MAGIC = 0x4342524B; // 'CBRK'
constexpr uint32_t SAVE_DATA_VERSION = 4;
>>>>>>> Stashed changes
constexpr size_t MAX_UPGRADE_SLOTS = 64;
constexpr size_t MAX_CODEX_SLOTS = 32;

struct SaveCodexEntry
{
	uint8_t discovered = 0;
	uint8_t pad[3]{};
	uint32_t killCount = 0;
	float maxRadiusSeen = 0.f;
};

struct SaveData
{
	uint32_t magic = SAVE_DATA_MAGIC;
	uint32_t version = SAVE_DATA_VERSION;

	std::array<int32_t, MAX_UPGRADE_SLOTS> upgradeLevels{};
<<<<<<< Updated upstream
	std::array<int64_t, ToIndex(Currency::Count)> wallet{};
=======
	int64_t money = 0;
	std::array<int64_t, 2> reservedWallet{};
>>>>>>> Stashed changes

	int32_t bestDepth = 0;
	int32_t specialCoresCollected = 0;
	float coreHpRemaining = 0.f;
	uint8_t coreCleared = 0;
	uint8_t reserved[3]{};

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalOreEarned = 0;
	int32_t bestChainDepth = 0;
	int32_t reserved2 = 0;

	std::array<SaveCodexEntry, MAX_CODEX_SLOTS> mineralCodex{};
};
