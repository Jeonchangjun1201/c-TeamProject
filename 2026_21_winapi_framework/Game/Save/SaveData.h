#pragma once
#include <array>
#include <cstdint>
#include <cstddef>

constexpr uint32_t SAVE_DATA_MAGIC = 0x4342524B; // 'CBRK'
constexpr uint32_t SAVE_DATA_VERSION = 3;
constexpr size_t MAX_UPGRADE_SLOTS = 64;

struct SaveData
{
	uint32_t magic = SAVE_DATA_MAGIC;
	uint32_t version = SAVE_DATA_VERSION;

	std::array<int32_t, MAX_UPGRADE_SLOTS> upgradeLevels{};
	int64_t money = 0;
	// Keep the v2 wallet slots so older saves can be migrated in place.
	std::array<int64_t, 2> reservedWallet{};

	int32_t bestDepth = 0;
	int32_t reservedStage = 0;
	float coreHpRemaining = 0.f;
	uint8_t coreCleared = 0;
	uint8_t reserved[3]{};

	uint64_t totalRuns = 0;
	uint64_t totalMineralsBroken = 0;
	int64_t totalMoneyEarned = 0;
	int32_t bestChainDepth = 0;
	int32_t reserved2 = 0;
};
