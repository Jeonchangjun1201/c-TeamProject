#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/Signal.h"
#include "Game/Data/UpgradeTable.h"
#include "Game/Domain/Interfaces.h"

class UpgradeTree
{
public:
	int GetLevel(UpgradeId id) const;
	bool IsUnlocked(UpgradeId id) const;
	bool IsMaxed(UpgradeId id) const;
	int64_t GetNextCost(UpgradeId id) const;
	bool CanBuy(UpgradeId id, const IWallet& wallet) const;
	bool Buy(UpgradeId id, IWallet& wallet);

	const std::array<int, UPGRADE_COUNT>& Levels() const { return m_levels; }
	void SetLevels(const std::array<int, UPGRADE_COUNT>& levels);

	Signal<UpgradeId, int>& OnUpgraded() { return m_onUpgraded; }

private:
	std::array<int, UPGRADE_COUNT> m_levels{};
	Signal<UpgradeId, int> m_onUpgraded;
};
