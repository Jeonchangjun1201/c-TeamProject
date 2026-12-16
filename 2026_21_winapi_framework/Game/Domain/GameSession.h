#pragma once
#include "Game/Domain/Progression.h"
#include "Game/Domain/RunReport.h"
#include "Game/Domain/StatBuilder.h"
#include "Game/Domain/UpgradeTree.h"
#include "Game/Domain/Wallet.h"

class GameSession
{
public:
	bool BuyUpgrade(UpgradeId id);
	void CommitRun(RunReport report);

	BuiltStats BuildCurrentStats() const;

	Wallet& GetWallet() { return m_wallet; }
	const Wallet& GetWallet() const { return m_wallet; }
	UpgradeTree& GetUpgrades() { return m_upgrades; }
	const UpgradeTree& GetUpgrades() const { return m_upgrades; }
	const Progression& GetProgression() const { return m_progression; }
	const RunReport& GetLastReport() const { return m_lastReport; }

private:
	Wallet m_wallet;
	UpgradeTree m_upgrades;
	Progression m_progression;
	RunReport m_lastReport;
};
