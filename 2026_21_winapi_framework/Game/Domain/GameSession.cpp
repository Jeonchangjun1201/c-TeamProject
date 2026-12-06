#include "Game/Domain/GameSession.h"
#include <algorithm>
#include <cmath>

bool GameSession::BuyUpgrade(UpgradeId id)
{
	return m_upgrades.Buy(id, m_wallet);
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

	if (report.coreBroken)
		m_progression.coreCleared = true;

	m_lastReport = report;
}

BuiltStats GameSession::BuildCurrentStats() const
{
	return StatBuilder::Build(m_upgrades.Levels());
}
