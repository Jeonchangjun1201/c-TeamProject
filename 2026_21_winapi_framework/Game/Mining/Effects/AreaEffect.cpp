#include "pch.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"
#include "Game/Domain/FeatureSet.h"
#include "Game/Mining/Effects/AreaEffect.h"

void AreaEffect::OnHit(
	const HitRequest& req,
	Vec2 hitPos,
	HitQueue& queue,
	const MineralField& query,
	const StatSheet& stats,
	const FeatureSet& features)
{
	if (req.depth >= 3)
		return;

	const bool allowSource =
		(req.source == HitSource::Player) ||
		(req.source == HitSource::Chain && features.Has(FeatureId::Syn_AreaChain));
	if (!allowSource)
		return;

	const float radius = stats.Get(StatId::AreaRadius);
	const float ratio = stats.Get(StatId::AreaDamageRatio);
	if (radius <= 0.f || ratio <= 0.f)
		return;

	m_scratch.clear();
	query.QueryCircle(hitPos, radius, m_scratch, req.target);

	const float splashDmg = req.damage * ratio;
	for (const auto& sample : m_scratch)
	{
		HitRequest splash{};
		splash.pos = sample.pos;
		splash.target = sample.handle;
		splash.damage = splashDmg;
		splash.source = HitSource::Area;
		splash.depth = req.depth + 1;
		queue.Push(splash);
	}
}
