#include "Game/Domain/StatBuilder.h"

#include "Game/Domain/CoreCollection.h"

namespace StatBuilder
{
	BuiltStats Build(const std::array<int, UPGRADE_COUNT>& levels, uint32_t cores)
	{
		BuiltStats out;
		for (size_t i = 0; i < UPGRADE_COUNT; ++i)
		{
			const int lv = levels[i];
			if (lv <= 0)
				continue;

			const UpgradeDef& def = UPGRADE_TABLE[i];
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

		if (CoreCollection::Complete(cores, 0)) out.stats.Multiply(StatId::Damage, 1.05f);
		if (CoreCollection::Complete(cores, 1)) out.stats.Multiply(StatId::FireRate, 1.1f);
		if (CoreCollection::Complete(cores, 2)) out.stats.AddFlat(StatId::Range, 12.f);
		if (CoreCollection::Complete(cores, 3)) out.stats.Multiply(StatId::RewardMultiplier, 1.1f);
		out.stats.Bake();
		return out;
	}
}
