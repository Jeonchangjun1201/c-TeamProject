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
	static constexpr float COMBO_TIMEOUT = 3.2f;
	float lastKill = -COMBO_TIMEOUT;
	int GetCombo() const { return m_elapsed - lastKill < COMBO_TIMEOUT ? m_combo : 0; }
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
	void RecordKill(const KillEvent& ev)
	{
		m_combo = GetCombo() + 1;
		lastKill = m_elapsed;
		const float comboRewardMultiplier = 1.f + std::min(2.f, m_combo * 0.04f);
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
		m_earned += finalReward;
	}

	void NoteDistance(float distance)
	{
		if (distance > m_maxDistance)
			m_maxDistance = distance;
	}

	void Tick(float dt) { m_elapsed += dt; }

	float GetElapsed() const { return m_elapsed; }

	RunReport ToReport() const
	{
		RunReport rep{};
		rep.maxDistance = m_maxDistance;
		rep.mineralsBroken = m_mineralsBroken;
		rep.maxChainDepth = m_maxChainDepth;
		rep.earned = m_earned;
		rep.visitedZones = visitedZones;
		rep.newCores = cores.found;
		return rep;
	}

private:
	float m_elapsed = 0.f;
	float m_maxDistance = 0.f;
	int m_combo = 0;
	int m_mineralsBroken = 0;
	int m_maxChainDepth = 0;
	int64_t m_earned = 0;
};
