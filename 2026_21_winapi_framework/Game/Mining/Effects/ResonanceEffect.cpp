#include "pch.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"
#include "Game/Domain/FeatureSet.h"
#include "Game/Mining/Effects/ResonanceEffect.h"

void ResonanceEffect::OnKill(
	const KillEvent& ev,
	HitQueue& queue,
	const MineralField& query,
	const StatSheet& stats,
	const FeatureSet& features)
{
	if (ev.type != MineralType::Resonance || ev.depth >= 3)
		return;

	const bool enhanced = features.Has(FeatureId::ResonanceBurst);
	const float radius = enhanced ? 82.f : 54.f;
	const float mult = enhanced ? 1.65f : 1.15f;
	const float dmg = std::max(ev.damage, stats.Get(StatId::Damage)) * mult;

	m_scratch.clear();
	query.QueryCircle(ev.pos, radius, m_scratch, ev.handle);
	for (const auto& sample : m_scratch)
	{
		HitRequest blast{};
		blast.pos = sample.pos;
		blast.target = sample.handle;
		blast.damage = dmg;
		blast.source = HitSource::Resonance;
		blast.depth = ev.depth + 1;
		queue.Push(blast);
	}
}
