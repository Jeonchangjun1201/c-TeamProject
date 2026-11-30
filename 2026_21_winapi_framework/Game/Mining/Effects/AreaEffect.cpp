#include "pch.h"
#include "Game/Mining/Effects/AreaEffect.h"

void AreaEffect::OnHit(
	const HitRequest& req,
	Vec2 hitPos,
	IHitQueue& queue,
	const IMineralQuery& query,
	const IStatReader& stats,
	const IFeatureFlags& features)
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
