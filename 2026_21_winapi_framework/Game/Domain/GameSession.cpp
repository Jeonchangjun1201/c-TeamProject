#include "Game/Domain/GameSession.h"
#include <algorithm>
#include <cmath>
#include "Game/Domain/CoreCollection.h"

bool GameSession::BuyUpgrade(UpgradeId id)
{
	return m_upgrades.Buy(id, m_wallet);
}

void GameSession::CommitRun(RunReport report)
{
	m_wallet.Add(report.earned);

	++m_progression.totalRuns;
	const int depth = static_cast<int>(std::lround(report.maxDistance));
	report.newRecord = depth > m_progression.bestDepth;
	m_progression.bestDepth = std::max(m_progression.bestDepth, depth);
	m_progression.visitedZones |= report.visitedZones;

	report.newCores &= CoreCollection::All & ~m_progression.coreMask;
	m_progression.coreMask |= report.newCores;
	report.completedCollection = report.newCores && m_progression.coreMask == CoreCollection::All;

	m_lastReport = report;
}

BuiltStats GameSession::BuildCurrentStats() const
{
	return StatBuilder::Build(m_upgrades.Levels(), m_progression.coreMask);
}
