#pragma once
#include <memory>
#include <vector>
#include "Game/Common/Signal.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/HitQueue.h"
#include "Game/Mining/IDamageReceiver.h"
#include "Game/Mining/IHitEffect.h"
#include "Game/Mining/IMineralQuery.h"

class HitResolver
{
public:
	HitResolver(
		HitQueue& queue,
		IDamageReceiver& receiver,
		const IMineralQuery& query,
		const IStatReader& stats,
		const IFeatureFlags& features,
		std::vector<std::unique_ptr<IOnHitEffect>> onHitEffects,
		std::vector<std::unique_ptr<IOnKillEffect>> onKillEffects);

	int Process(int maxPerFrame = 256);

	Signal<const KillEvent&>& OnKill() { return m_onKill; }
	Signal<const DamageEvent&>& OnDamage() { return m_onDamage; }

private:
	HitQueue& m_queue;
	IDamageReceiver& m_receiver;
	const IMineralQuery& m_query;
	const IStatReader& m_stats;
	const IFeatureFlags& m_features;
	std::vector<std::unique_ptr<IOnHitEffect>> m_onHitEffects;
	std::vector<std::unique_ptr<IOnKillEffect>> m_onKillEffects;

	Signal<const KillEvent&> m_onKill;
	Signal<const DamageEvent&> m_onDamage;
};
