#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "Game/Common/GameTypes.h"
#include "Game/Domain/RunReport.h"
#include "Game/Mining/HitTypes.h"

class RunLedger
{
public:
	void RecordKill(const KillEvent& ev, float comboRewardMultiplier = 1.f)
	{
		++m_mineralsBroken;
		if (ev.depth > m_maxChainDepth)
			m_maxChainDepth = ev.depth;
		NoteDistance(ev.pos.Length());
		const int64_t finalReward = std::max<int64_t>(1,
			static_cast<int64_t>(std::llround(static_cast<double>(ev.reward) * static_cast<double>(comboRewardMultiplier))));
		m_moneyEarned += finalReward;
	}

	void NoteDistance(float distance)
	{
		if (distance > m_maxDistance)
			m_maxDistance = distance;
	}

	void Tick(float dt) { m_elapsed += dt; }

	float GetElapsed() const { return m_elapsed; }
	float GetMaxDistance() const { return m_maxDistance; }
	int GetMineralsBroken() const { return m_mineralsBroken; }
	int GetMaxChainDepth() const { return m_maxChainDepth; }
	int64_t GetMoneyEarned() const { return m_moneyEarned; }

	float GetMoneyPerSecond() const
	{
		if (m_elapsed < 0.25f)
			return 0.f;
		return static_cast<float>(m_moneyEarned) / m_elapsed;
	}

	RunReport ToReport() const
	{
		RunReport rep{};
		rep.elapsedSeconds = m_elapsed;
		rep.maxDistance = m_maxDistance;
		rep.mineralsBroken = m_mineralsBroken;
		rep.maxChainDepth = m_maxChainDepth;
		rep.moneyEarned = m_moneyEarned;
		return rep;
	}

private:
	float m_elapsed = 0.f;
	float m_maxDistance = 0.f;
	int m_mineralsBroken = 0;
	int m_maxChainDepth = 0;
	int64_t m_moneyEarned = 0;
};
