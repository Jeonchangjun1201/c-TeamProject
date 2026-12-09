#include "Game/Domain/GameSession.h"
#include <algorithm>
#include <cmath>

bool GameSession::BuyUpgrade(UpgradeId id)
{
	return m_upgrades.Buy(id, m_wallet);
}

void GameSession::CommitRun(RunReport report)
{
	m_wallet.Add(report.moneyEarned);

	++m_progression.totalRuns;
	m_progression.totalMineralsBroken += static_cast<uint64_t>(std::max(0, report.mineralsBroken));
	m_progression.totalMoneyEarned += report.moneyEarned;
	m_progression.bestChainDepth = std::max(m_progression.bestChainDepth, report.maxChainDepth);
	m_progression.bestDepth = std::max(m_progression.bestDepth, static_cast<int>(std::lround(report.maxDistance)));

	m_lastReport = report;
}

BuiltStats GameSession::BuildCurrentStats() const
{
	return StatBuilder::Build(m_upgrades.Levels());
}
