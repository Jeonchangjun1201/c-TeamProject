#pragma once
#include <array>
#include <cstdint>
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

private:
	// 스킬 레벨만 저장한다. 인덱스 = UpgradeId, 처음엔 전부 0
	// 해금/가격/구매 가능 여부는 이 배열과 UpgradeTable을 같이 보고 판단한다
	std::array<int, UPGRADE_COUNT> m_levels{};
};
