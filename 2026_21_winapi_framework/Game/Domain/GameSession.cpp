#include "Game/Domain/GameSession.h"
#include <algorithm>
#include "Game/Data/StageTable.h"

GameSession::GameSession(ISaveStorage* storage)
	: m_storage(storage)
{
	m_progression.coreHpRemaining = GetStageDef(MAX_STAGE).coreHp;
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

void GameSession::SelectStage(int stage)
{
	m_progression.selectedStage = std::clamp(stage, 1, m_progression.unlockedStage);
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

	// Unlock next stage when breaking the layer's core OR breaking enough minerals
	const StageDef& stageDef = GetStageDef(report.stage);
	if (report.stage == m_progression.unlockedStage &&
		m_progression.unlockedStage < MAX_STAGE &&
		(report.coreBroken || report.mineralsBroken >= 25))
	{
		++m_progression.unlockedStage;
		report.unlockedNextStage = true;
	}

	if (stageDef.isFinalCore)
	{
		m_progression.coreHpRemaining = std::max(0.f, report.coreHpAfter);
		if (report.coreBroken)
		{
			m_progression.coreCleared = true;
			m_progression.coreHpRemaining = 0.f;
		}
	}

	m_lastReport = report;
	Save();
}

BuiltStats GameSession::BuildCurrentStats() const
{
	return StatBuilder::Build(m_upgrades.Levels());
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

	m_progression.unlockedStage = std::clamp(data.unlockedStage, 1, MAX_STAGE);
	m_progression.selectedStage = std::clamp(data.selectedStage, 1, m_progression.unlockedStage);
	m_progression.coreHpRemaining = std::max(0.f, data.coreHpRemaining);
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

	data.unlockedStage = m_progression.unlockedStage;
	data.selectedStage = m_progression.selectedStage;
	data.coreHpRemaining = m_progression.coreHpRemaining;
	data.coreCleared = m_progression.coreCleared ? 1 : 0;
	data.totalRuns = m_progression.totalRuns;
	data.totalMineralsBroken = m_progression.totalMineralsBroken;
	data.totalOreEarned = m_progression.totalOreEarned;
	data.bestChainDepth = m_progression.bestChainDepth;
	return data;
}
