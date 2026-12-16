#include "pch.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"
#include "Game/Domain/FeatureSet.h"
#include "Game/Mining/Effects/ChainEffect.h"

void ChainEffect::OnKill(
	const KillEvent& ev,
	HitQueue& queue,
	const MineralField& query,
	const StatSheet& stats,
	const FeatureSet& features)
{
	if (ev.depth >= 3)
		return;

	const bool allowSource =
		(ev.source == HitSource::Player) ||
		(ev.source == HitSource::Chain) ||
		(ev.source == HitSource::Laser) ||
		(ev.source == HitSource::Drone && features.Has(FeatureId::Syn_ChainDrone));
	if (!allowSource)
		return;

	const int maxTargets = static_cast<int>(stats.Get(StatId::ChainCount));
	const float range = stats.Get(StatId::ChainRange);
	const float decay = stats.Get(StatId::ChainDecay);
	if (maxTargets <= 0 || range <= 0.f || decay <= 0.f)
		return;

	m_scratch.clear();
	query.QueryCircle(ev.pos, range, m_scratch, ev.handle);
	if (m_scratch.empty())
		return;

	std::sort(m_scratch.begin(), m_scratch.end(), [&](const MineralSample& a, const MineralSample& b)
	{
		return (a.pos - ev.pos).LengthSquared() < (b.pos - ev.pos).LengthSquared();
	});

	const int count = std::min(maxTargets, static_cast<int>(m_scratch.size()));
	const float nextDmg = ev.damage * decay;
	for (int i = 0; i < count; ++i)
	{
		HitRequest chain{};
		chain.pos = m_scratch[i].pos;
		chain.target = m_scratch[i].handle;
		chain.damage = nextDmg;
		chain.source = HitSource::Chain;
		chain.depth = ev.depth + 1;
		queue.Push(chain);
	}
}
