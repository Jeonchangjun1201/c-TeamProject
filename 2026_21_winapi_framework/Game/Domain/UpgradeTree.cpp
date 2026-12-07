#include "Game/Domain/UpgradeTree.h"
#include "Game/Domain/Formulas.h"

int UpgradeTree::GetLevel(UpgradeId id) const
{
	return m_levels[ToIndex(id)];
}

// 부모 없으면 처음부터 열림. 있으면 부모를 1레벨 이상 찍어야 열린다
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

// 지금 레벨 0이면 baseCost. 그 다음부터 baseCost * growthRate^레벨
int64_t UpgradeTree::GetNextCost(UpgradeId id) const
{
	const UpgradeDef& def = GetUpgradeDef(id);
	return Formulas::UpgradeCost(def.baseCost, def.growthRate, GetLevel(id));
}

// 열려 있고, 만렙이 아니고, 지갑에 다음 비용만큼 돈이 있을 때
bool UpgradeTree::CanBuy(UpgradeId id, const IWallet& wallet) const
{
	if (!IsUnlocked(id) || IsMaxed(id))
		return false;
	const Currency currency = GetUpgradeDef(id).currency;
	return wallet.Get(currency) >= GetNextCost(id);
}

// 살 수 있으면 돈을 깎고 레벨을 1 올린다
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
