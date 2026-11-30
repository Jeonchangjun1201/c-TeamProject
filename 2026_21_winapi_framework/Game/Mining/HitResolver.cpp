#include "pch.h"
#include "Game/Mining/HitResolver.h"

HitResolver::HitResolver(
	HitQueue& queue,
	IDamageReceiver& receiver,
	const IMineralQuery& query,
	const IStatReader& stats,
	const IFeatureFlags& features,
	std::vector<std::unique_ptr<IOnHitEffect>> onHitEffects,
	std::vector<std::unique_ptr<IOnKillEffect>> onKillEffects)
	: m_queue(queue)
	, m_receiver(receiver)
	, m_query(query)
	, m_stats(stats)
	, m_features(features)
	, m_onHitEffects(std::move(onHitEffects))
	, m_onKillEffects(std::move(onKillEffects))
{
}

int HitResolver::Process(int maxPerFrame)
{
	int processed = 0;
	HitRequest req{};
	while (processed < maxPerFrame && m_queue.TryPop(req))
	{
		++processed;
		HitResult result = m_receiver.ApplyHit(req);
		if (!result.applied)
			continue;

		const bool killed = result.kill.has_value();
		m_onDamage.Emit(DamageEvent{
			result.hitPos,
			result.appliedDamage,
			req.source,
			req.isCrit,
			killed
		});

		for (auto& effect : m_onHitEffects)
		{
			effect->OnHit(req, result.hitPos, m_queue, m_query, m_stats, m_features);
		}

		if (killed)
		{
			const KillEvent& killEv = *result.kill;
			for (auto& effect : m_onKillEffects)
			{
				effect->OnKill(killEv, m_queue, m_query, m_stats, m_features);
			}
			m_onKill.Emit(killEv);
		}
	}
	return processed;
}
