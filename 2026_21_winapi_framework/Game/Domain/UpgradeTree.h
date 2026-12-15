<<<<<<< Updated upstream
#pragma once
=======
﻿#pragma once
#include <algorithm>
>>>>>>> Stashed changes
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

	void SetSpecialCores(int count) { m_specialCores = (std::max)(0, count); }
	int GetSpecialCores() const { return m_specialCores; }

	const std::array<int, UPGRADE_COUNT>& Levels() const { return m_levels; }
<<<<<<< Updated upstream
	void SetLevels(const std::array<int, UPGRADE_COUNT>& levels);

	Signal<UpgradeId, int>& OnUpgraded() { return m_onUpgraded; }

private:
	std::array<int, UPGRADE_COUNT> m_levels{};
	Signal<UpgradeId, int> m_onUpgraded;
=======
	std::array<int, UPGRADE_COUNT>& Levels() { return m_levels; }

private:
	std::array<int, UPGRADE_COUNT> m_levels{};
	int m_specialCores = 0;
>>>>>>> Stashed changes
};
