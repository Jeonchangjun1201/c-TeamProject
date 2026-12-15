#include "Game/Domain/GameSession.h"
#include <algorithm>

<<<<<<< Updated upstream
GameSession::GameSession(ISaveStorage* storage)
	: m_storage(storage)
{
	Load();
}

void GameSession::Load()
=======
bool GameSession::BuyUpgrade(UpgradeId id)
{
	SyncUnlockGates();
	return m_upgrades.Buy(id, m_wallet);
}

void GameSession::SyncUnlockGates()
{
	m_upgrades.SetSpecialCores(m_progression.specialCoresCollected);
}

void GameSession::CommitRun(RunReport report)
>>>>>>> Stashed changes
{
	if (!m_storage)
		return;
	SaveData data{};
	if (m_storage->Load(data))
	{
		ApplySaveData(data);
	}
}

void GameSession::Save() const
{
	if (!m_storage)
		return;
	m_storage->Save(MakeSaveData());
}

bool GameSession::BuyUpgrade(UpgradeId id)
{
	if (!m_upgrades.Buy(id, m_wallet))
		return false;
	Save();
	return true;
}

void GameSession::CommitRun(RunReport report)
{
	for (size_t i = 0; i < ToIndex(Currency::Count); ++i)
	{
		if (report.earned[i] > 0)
			m_wallet.Add(static_cast<Currency>(i), report.earned[i]);
	}

	++m_progression.totalRuns;
	m_progression.totalMineralsBroken += static_cast<uint64_t>(std::max(0, report.mineralsBroken));
	m_progression.totalOreEarned += report.earned[ToIndex(Currency::Ore)];
	m_progression.bestChainDepth = std::max(m_progression.bestChainDepth, report.maxChainDepth);
	m_progression.bestDepth = std::max(m_progression.bestDepth, static_cast<int>(std::lround(report.maxDistance)));
	SyncUnlockGates();

	if (report.coreBroken)
		m_progression.coreCleared = true;

	m_lastReport = report;
	Save();
}

BuiltStats GameSession::BuildCurrentStats() const
{
	return StatBuilder::Build(m_upgrades.Levels());
}

<<<<<<< Updated upstream
void GameSession::ApplySaveData(const SaveData& data)
{
	if (data.magic != SAVE_DATA_MAGIC || data.version != SAVE_DATA_VERSION)
		return;

	std::array<int, UPGRADE_COUNT> levels{};
	for (size_t i = 0; i < UPGRADE_COUNT && i < MAX_UPGRADE_SLOTS; ++i)
	{
		levels[i] = data.upgradeLevels[i];
	}
	m_upgrades.SetLevels(levels);
	m_wallet.SetRaw(data.wallet);

	m_progression.bestDepth = std::max(0, data.bestDepth);
	m_progression.coreCleared = (data.coreCleared != 0);
	m_progression.totalRuns = data.totalRuns;
	m_progression.totalMineralsBroken = data.totalMineralsBroken;
	m_progression.totalOreEarned = data.totalOreEarned;
	m_progression.bestChainDepth = std::max(0, data.bestChainDepth);
}

SaveData GameSession::MakeSaveData() const
{
	SaveData data{};
	data.magic = SAVE_DATA_MAGIC;
	data.version = SAVE_DATA_VERSION;

	const auto& levels = m_upgrades.Levels();
	for (size_t i = 0; i < UPGRADE_COUNT && i < MAX_UPGRADE_SLOTS; ++i)
	{
		data.upgradeLevels[i] = levels[i];
	}
	data.wallet = m_wallet.Raw();

	data.bestDepth = m_progression.bestDepth;
	data.coreCleared = m_progression.coreCleared ? 1 : 0;
	data.totalRuns = m_progression.totalRuns;
	data.totalMineralsBroken = m_progression.totalMineralsBroken;
	data.totalOreEarned = m_progression.totalOreEarned;
	data.bestChainDepth = m_progression.bestChainDepth;
	return data;
=======
SaveData GameSession::ToSaveData() const
{
	SaveData data{};
	data.money = m_wallet.GetMoney();
	data.bestDepth = m_progression.bestDepth;
	data.specialCoresCollected = m_progression.specialCoresCollected;
	data.totalRuns = m_progression.totalRuns;
	data.totalMineralsBroken = m_progression.totalMineralsBroken;
	data.totalMoneyEarned = m_progression.totalMoneyEarned;
	data.bestChainDepth = m_progression.bestChainDepth;

	for (size_t i = 0; i < UPGRADE_COUNT && i < MAX_UPGRADE_SLOTS; ++i)
		data.upgradeLevels[i] = m_upgrades.Levels()[i];

	for (size_t i = 0; i < MINERAL_COUNT && i < MAX_CODEX_SLOTS; ++i)
	{
		data.mineralCodex[i].discovered = m_progression.mineralCodex[i].discovered;
		data.mineralCodex[i].killCount = m_progression.mineralCodex[i].killCount;
		data.mineralCodex[i].maxRadiusSeen = m_progression.mineralCodex[i].maxRadiusSeen;
	}
	return data;
}

void GameSession::ApplySaveData(const SaveData& data)
{
	m_wallet.SetMoney(data.money);
	m_progression.bestDepth = data.bestDepth;
	m_progression.specialCoresCollected = data.specialCoresCollected;
	m_progression.totalRuns = data.totalRuns;
	m_progression.totalMineralsBroken = data.totalMineralsBroken;
	m_progression.totalMoneyEarned = data.totalMoneyEarned;
	m_progression.bestChainDepth = data.bestChainDepth;

	for (size_t i = 0; i < UPGRADE_COUNT && i < MAX_UPGRADE_SLOTS; ++i)
		m_upgrades.Levels()[i] = data.upgradeLevels[i];

	for (size_t i = 0; i < MINERAL_COUNT && i < MAX_CODEX_SLOTS; ++i)
	{
		m_progression.mineralCodex[i].discovered = data.mineralCodex[i].discovered;
		m_progression.mineralCodex[i].killCount = data.mineralCodex[i].killCount;
		m_progression.mineralCodex[i].maxRadiusSeen = data.mineralCodex[i].maxRadiusSeen;
	}
	SyncUnlockGates();
>>>>>>> Stashed changes
}
