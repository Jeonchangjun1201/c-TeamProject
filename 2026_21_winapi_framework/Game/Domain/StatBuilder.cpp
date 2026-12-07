#include "Game/Domain/StatBuilder.h"

namespace StatBuilder
{
	static void AddBonus(StatSheet& stats, const StatBonus& bonus, float level)
	{
		if (bonus.stat == StatId::Count)
			return;
		if (bonus.flat != 0.f)
			stats.AddFlat(bonus.stat, bonus.flat * level);
		if (bonus.percent != 0.f)
			stats.AddPercent(bonus.stat, bonus.percent * level);
	}

	BuiltStats Build(const std::array<int, UPGRADE_COUNT>& levels)
	{
		BuiltStats out;
		for (const UpgradeDef& def : UPGRADE_TABLE)
		{
			const int level = levels[ToIndex(def.id)];
			if (level <= 0)
				continue;

			AddBonus(out.stats, def.bonus1, static_cast<float>(level));
			AddBonus(out.stats, def.bonus2, static_cast<float>(level));
			if (def.feature != FeatureId::Count)
				out.features.Set(def.feature, true);
		}

		out.stats.Bake();
		return out;
	}
}
