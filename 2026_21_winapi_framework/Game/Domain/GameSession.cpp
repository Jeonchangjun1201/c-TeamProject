#include "Game/Domain/GameSession.h"
#include <algorithm>
#include <cmath>

bool GameSession::BuyUpgrade(UpgradeId id) // 구매처리를 위해서 중간 매개체 역할
{
	return m_upgrades.Buy(id, m_wallet);
}

void GameSession::CommitRun(RunReport report) //Run 끝나고 번 돈·기록 세션에 합치는 역할
{
	m_wallet.Add(report.moneyEarned);

	++m_progression.totalRuns;
	m_progression.totalMineralsBroken += static_cast<uint64_t>(std::max(0, report.mineralsBroken));
	m_progression.totalMoneyEarned += report.moneyEarned;
	m_progression.bestChainDepth = std::max(m_progression.bestChainDepth, report.maxChainDepth);
	m_progression.bestDepth = std::max(m_progression.bestDepth, static_cast<int>(std::lround(report.maxDistance)));

	m_lastReport = report;
}

BuiltStats GameSession::BuildCurrentStats() const // Run 시작 때 레벨 배열을 StatBuilder를 통해서 스탯으로 만듦
{
	return StatBuilder::Build(m_upgrades.Levels());
}
