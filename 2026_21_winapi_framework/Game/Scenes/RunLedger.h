#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include "Game/Common/GameTypes.h"
#include "Game/Domain/RunReport.h"
#include "Game/Mining/HitTypes.h"

class RunLedger
{
public:
	RunLedger(int stage, bool stageHadCore)
		: m_stage(stage)
		, m_stageHadCore(stageHadCore)
	{
	}

	void RecordKill(const KillEvent& ev, float comboRewardMultiplier = 1.f)
	{
		++m_mineralsBroken;
		if (ev.depth > m_maxChainDepth)
			m_maxChainDepth = ev.depth;
		const int64_t finalReward = std::max<int64_t>(1,
			static_cast<int64_t>(std::llround(static_cast<double>(ev.reward) * static_cast<double>(comboRewardMultiplier))));
		m_earned[ToIndex(ev.currency)] += finalReward;
		if (ev.isCore)
			m_coreBroken = true;
	}

	void Tick(float dt) { m_elapsed += dt; }

	int GetStage() const { return m_stage; }
	float GetElapsed() const { return m_elapsed; }
	int GetMineralsBroken() const { return m_mineralsBroken; }
	int GetMaxChainDepth() const { return m_maxChainDepth; }
	int64_t GetEarned(Currency c) const { return m_earned[ToIndex(c)]; }
	bool IsCoreBroken() const { return m_coreBroken; }

	float GetOrePerSecond() const
	{
		if (m_elapsed < 0.25f)
			return 0.f;
		return static_cast<float>(m_earned[ToIndex(Currency::Ore)]) / m_elapsed;
	}

	RunReport ToReport(float coreHpAfter) const
	{
		RunReport rep{};
		rep.stage = m_stage;
		rep.elapsedSeconds = m_elapsed;
		rep.mineralsBroken = m_mineralsBroken;
		rep.maxChainDepth = m_maxChainDepth;
		rep.earned = m_earned;
		rep.stageHadCore = m_stageHadCore;
		rep.coreHpAfter = coreHpAfter;
		rep.coreBroken = m_coreBroken;
		return rep;
	}

private:
	int m_stage = 1;
	bool m_stageHadCore = false;
	float m_elapsed = 0.f;
	int m_mineralsBroken = 0;
	int m_maxChainDepth = 0;
	std::array<int64_t, ToIndex(Currency::Count)> m_earned{};
	bool m_coreBroken = false;
};
