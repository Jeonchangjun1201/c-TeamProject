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

	inline float MineralBaseHp(int stage)
	{
		const int s = std::max(1, stage);
		return 18.f * std::pow(1.65f, static_cast<float>(s - 1));
	}

	inline int64_t MineralReward(int64_t baseReward, int stage, float rewardMultiplier)
	{
		const int s = std::max(1, stage);
		const double stageScale = std::pow(1.45, static_cast<double>(s - 1));
		const double raw = static_cast<double>(baseReward) * stageScale * static_cast<double>(rewardMultiplier);
		return std::max<int64_t>(1, static_cast<int64_t>(std::llround(raw)));
	}
}
