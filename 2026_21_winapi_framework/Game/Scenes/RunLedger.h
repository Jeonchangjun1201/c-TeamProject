#pragma once
#include <algorithm>
#include "Game/Data/DepthTable.h"
#include "Game/Domain/CoreCollection.h"
#include "Game/Data/MineralTable.h"
#include <array>
#include <cmath>
#include <cstdint>
#include "Game/Common/GameTypes.h"
#include "Game/Domain/RunReport.h"
#include "Game/Mining/HitTypes.h"

class RunLedger
{
public:
	CoreCollection cores;
	uint32_t visitedZones = 0;
	int zone = -1;
	bool firstVisit = false;
	float zoneStart = 0.f;
	float lastKill = -10.f;
	void Visit(float distance)
	{
		const int next = ZoneIndex(distance);
		if (zone == next) return;
		// Avoid retriggering when hovering at a boundary.
		if (zone >= 0 && next < zone && ZoneIndex(distance + 8.f) == zone) return;
		zone = next;
		zoneStart = m_elapsed;
		firstVisit = !(visitedZones & (1u << zone));
		visitedZones |= 1u << zone;
	}
	uint32_t lastDiscovery = 0;
	float discoveryUntil = 0.f;
	void RecordKill(const KillEvent& ev, float comboRewardMultiplier = 1.f)
	{
		lastKill = m_elapsed;
		++m_mineralsBroken;
		if (ev.isCore && cores.Record(ev.coreBit))
		{
			lastDiscovery = ev.coreBit;
			discoveryUntil = m_elapsed + 2.f;
		}
		if (ev.depth > m_maxChainDepth)
			m_maxChainDepth = ev.depth;
		NoteDistance(ev.pos.Length());
		const int64_t finalReward = std::max<int64_t>(1,
			static_cast<int64_t>(std::llround(static_cast<double>(ev.reward) * static_cast<double>(comboRewardMultiplier))));
		m_earned[ToIndex(ev.currency)] += finalReward;
		if (ev.isCore)
			m_coreBroken = true;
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
	int64_t GetEarned(Currency c) const { return m_earned[ToIndex(c)]; }
	bool IsCoreBroken() const { return m_coreBroken; }

	float GetOrePerSecond() const
	{
		if (m_elapsed < 0.25f)
			return 0.f;
		return static_cast<float>(m_earned[ToIndex(Currency::Ore)]) / m_elapsed;
	}

	RunReport ToReport() const
	{
		RunReport rep{};
		rep.elapsedSeconds = m_elapsed;
		rep.maxDistance = m_maxDistance;
		rep.mineralsBroken = m_mineralsBroken;
		rep.maxChainDepth = m_maxChainDepth;
		rep.earned = m_earned;
		rep.coreBroken = m_coreBroken;
		rep.visitedZones = visitedZones;
		rep.newCores = cores.found;
		return rep;
	}

private:
	float m_elapsed = 0.f;
	float m_maxDistance = 0.f;
	int m_mineralsBroken = 0;
	int m_maxChainDepth = 0;
	std::array<int64_t, ToIndex(Currency::Count)> m_earned{};
	bool m_coreBroken = false;
};
