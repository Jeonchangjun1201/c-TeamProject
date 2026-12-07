#include "Game/Domain/UpgradeTree.h"
#include "Game/Domain/Formulas.h"

int UpgradeTree::GetLevel(UpgradeId id) const
{
	return m_levels[ToIndex(id)];
}

bool UpgradeTree::IsUnlocked(UpgradeId id) const
{
	const UpgradeDef& def = GetUpgradeDef(id);
	if (!HasParent(def))
		return true;
	return GetLevel(def.parent) >= 1;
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
	const Currency currency = GetUpgradeDef(id).currency;
	return wallet.Get(currency) >= GetNextCost(id);
}

bool UpgradeTree::Buy(UpgradeId id, IWallet& wallet)
{
	if (!CanBuy(id, wallet))
		return false;
	const Currency currency = GetUpgradeDef(id).currency;
	if (!wallet.TrySpend(currency, GetNextCost(id)))
		return false;

	++m_levels[ToIndex(id)];
	return true;
}
