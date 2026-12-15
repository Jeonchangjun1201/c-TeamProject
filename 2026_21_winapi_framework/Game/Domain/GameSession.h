#pragma once
#include "Game/Domain/Progression.h"
#include "Game/Domain/RunReport.h"
#include "Game/Domain/StatBuilder.h"
#include "Game/Domain/UpgradeTree.h"
#include "Game/Domain/Wallet.h"
<<<<<<< Updated upstream
#include "Game/Save/ISaveStorage.h"
=======
#include "Game/Save/SaveData.h"
>>>>>>> Stashed changes

class GameSession
{
public:
	explicit GameSession(ISaveStorage* storage = nullptr);

	void Load();
	void Save() const;

	bool BuyUpgrade(UpgradeId id);
	void CommitRun(RunReport report);
	void SyncUnlockGates();

	BuiltStats BuildCurrentStats() const;

	Wallet& GetWallet() { return m_wallet; }
	const Wallet& GetWallet() const { return m_wallet; }
	UpgradeTree& GetUpgrades() { return m_upgrades; }
	const UpgradeTree& GetUpgrades() const { return m_upgrades; }
	Progression& GetProgression() { return m_progression; }
	const Progression& GetProgression() const { return m_progression; }
	const RunReport& GetLastReport() const { return m_lastReport; }

<<<<<<< Updated upstream
	void ApplySaveData(const SaveData& data);
	SaveData MakeSaveData() const;
=======
	SaveData ToSaveData() const;
	void ApplySaveData(const SaveData& data);
>>>>>>> Stashed changes

private:
	ISaveStorage* m_storage = nullptr;
	Wallet m_wallet;
	UpgradeTree m_upgrades;
	Progression m_progression;
	RunReport m_lastReport;
};
