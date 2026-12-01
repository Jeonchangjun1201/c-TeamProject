#include "Game/Domain/StatBuilder.h"

namespace StatBuilder
{
	BuiltStats Build(const std::array<int, UPGRADE_COUNT>& levels)
	{
		BuiltStats out;
		for (size_t i = 0; i < UPGRADE_COUNT; ++i)
		{
			const int lv = levels[i];
			const UpgradeDef& def = UPGRADE_TABLE[i];
			if (lv <= 0 || !IsMiningUpgrade(def.id))
				continue;

			const float fLv = static_cast<float>(lv);

			if (def.hasStat)
			{
				if (def.flatPerLevel != 0.f)
					out.stats.AddFlat(def.stat, def.flatPerLevel * fLv);
				if (def.addPctPerLevel != 0.f)
					out.stats.AddPercent(def.stat, def.addPctPerLevel * fLv);
			}
			if (def.hasStat2)
			{
				if (def.flatPerLevel2 != 0.f)
					out.stats.AddFlat(def.stat2, def.flatPerLevel2 * fLv);
				if (def.addPctPerLevel2 != 0.f)
					out.stats.AddPercent(def.stat2, def.addPctPerLevel2 * fLv);
			}
			if (def.unlocksFeature)
			{
				out.features.Set(def.feature, true);
			}
		}

		out.stats.Bake();
		return out;
	}
}
