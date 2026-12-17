#include "pch.h"
#include "Game/World/RunDriver.h"
#include "Game/Mining/HitQueue.h"
#include "Game/Mining/HitResolver.h"
#include "Game/Presentation/DamageTextSystem.h"
#include <utility>

RunDriver::RunDriver(HitQueue& queue, HitResolver& resolver, DamageTextSystem& damageText, const bool& finished)
	: m_queue(queue), m_resolver(resolver), m_damageText(damageText), m_finished(finished)
{
}

void RunDriver::SetOnMineralBroken(std::function<void(const KillEvent&)> callback)
{
	m_onMineralBroken = std::move(callback);
}

void RunDriver::FixedUpdate(float)
{
	// Bound the work from chain reactions in one physics step.
	constexpr int maxHitsPerStep = 256;
	HitRequest request{};
	for (int i = 0; i < maxHitsPerStep && !m_finished && m_queue.TryPop(request); ++i)
	{
		const HitResult result = m_resolver.Resolve(request);
		if (!result.applied)
			continue;
		m_damageText.Spawn({ result.hitPos, result.appliedDamage, request.source, request.isCrit });
		if (result.kill && m_onMineralBroken)
			m_onMineralBroken(*result.kill);
	}
}
