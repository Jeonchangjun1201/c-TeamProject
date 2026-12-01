#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Formulas
{
	inline int64_t UpgradeCost(int64_t baseCost, float growthRate, int level)
	{
		if (level <= 0)
			return baseCost;
		const double raw = static_cast<double>(baseCost) * std::pow(static_cast<double>(growthRate), static_cast<double>(level));
		return std::max<int64_t>(1, static_cast<int64_t>(std::llround(raw)));
	}

	inline int64_t MineralReward(int64_t baseReward, float rewardMultiplier)
	{
		const double raw = static_cast<double>(baseReward) * static_cast<double>(std::max(0.f, rewardMultiplier));
		return std::max<int64_t>(1, static_cast<int64_t>(std::llround(raw)));
	}
}
