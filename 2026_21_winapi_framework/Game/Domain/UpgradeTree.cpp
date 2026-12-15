#include "Game/Domain/UpgradeTree.h"
#include <algorithm>
#include "Game/Domain/Formulas.h"

int UpgradeTree::GetLevel(UpgradeId id) const
{
	return m_levels[static_cast<size_t>(id)];
}

bool UpgradeTree::IsUnlocked(UpgradeId id) const
{
	const UpgradeDef& def = GetUpgradeDef(id);
<<<<<<< Updated upstream
	bool hasAnyParent = false;
	for (int p : def.parents)
	{
		if (p < 0 || static_cast<size_t>(p) >= UPGRADE_COUNT)
			continue;
		hasAnyParent = true;
		if (m_levels[static_cast<size_t>(p)] >= 1)
			return true;
	}
	return !hasAnyParent;
=======
	if (HasParent(def) && GetLevel(def.parent) < 1)
		return false;
	if (def.requiredCores > 0 && m_specialCores < def.requiredCores)
		return false;
	return true;
>>>>>>> Stashed changes
}

bool UpgradeTree::IsMaxed(UpgradeId id) const
{
	return GetLevel(id) >= GetUpgradeDef(id).maxLevel;
}

int64_t UpgradeTree::GetNextCost(UpgradeId id) const
{
	const UpgradeDef& def = GetUpgradeDef(id);
	return Formulas::UpgradeCost(def.baseCost, def.growthRate, GetLevel(id));
}

bool UpgradeTree::CanBuy(UpgradeId id, const IWallet& wallet) const
{
	if (!IsUnlocked(id) || IsMaxed(id))
		return false;
	const UpgradeDef& def = GetUpgradeDef(id);
	return wallet.Get(def.currency) >= GetNextCost(id);
}

bool UpgradeTree::Buy(UpgradeId id, IWallet& wallet)
{
	if (!CanBuy(id, wallet))
		return false;
	const UpgradeDef& def = GetUpgradeDef(id);
	const int64_t cost = GetNextCost(id);
	if (!wallet.TrySpend(def.currency, cost))
		return false;

	int& lv = m_levels[static_cast<size_t>(id)];
	++lv;
	m_onUpgraded.Emit(id, lv);
	return true;
}

void UpgradeTree::SetLevels(const std::array<int, UPGRADE_COUNT>& levels)
{
	for (size_t i = 0; i < UPGRADE_COUNT; ++i)
	{
		m_levels[i] = std::clamp(levels[i], 0, UPGRADE_TABLE[i].maxLevel);
	}
}
