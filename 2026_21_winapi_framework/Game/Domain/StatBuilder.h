#pragma once
#include <array>
#include "Game/Data/UpgradeTable.h"
#include "Game/Domain/FeatureSet.h"
#include "Game/Domain/StatSheet.h"

struct BuiltStats
{
	StatSheet stats;
	FeatureSet features;
};

namespace StatBuilder
{
	BuiltStats Build(const std::array<int, UPGRADE_COUNT>& levels, uint32_t cores = 0);
}
