#include "Game/Domain/GameSession.h"
#include <algorithm>
#include "Game/Domain/CoreCollection.h"

GameSession::GameSession(ISaveStorage* storage)
	: m_storage(storage)
{
	Load();
}

void GameSession::Load()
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
	const int depth = static_cast<int>(std::lround(report.maxDistance));
	report.newRecord = depth > m_progression.bestDepth;
	m_progression.bestDepth = std::max(m_progression.bestDepth, depth);
	m_progression.visitedZones |= report.visitedZones;

	report.newCores &= CoreCollection::All & ~m_progression.coreMask;
	m_progression.coreMask |= report.newCores;
	report.completedCollection = report.newCores && m_progression.coreMask == CoreCollection::All;

	m_lastReport = report;
	Save();
}

BuiltStats GameSession::BuildCurrentStats() const
{
	return StatBuilder::Build(m_upgrades.Levels(), m_progression.coreMask);
}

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
	m_progression.coreMask = data.coreMask & CoreCollection::All;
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
	data.coreMask = m_progression.coreMask;
	data.coreCleared = data.coreMask == CoreCollection::All;
	data.totalRuns = m_progression.totalRuns;
	data.totalMineralsBroken = m_progression.totalMineralsBroken;
	data.totalOreEarned = m_progression.totalOreEarned;
	data.bestChainDepth = m_progression.bestChainDepth;
	return data;
}
