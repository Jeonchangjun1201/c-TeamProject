#pragma once
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/HitTypes.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class IOnHitEffect
{
public:
	virtual ~IOnHitEffect() = default;
	virtual void OnHit(
		const HitRequest& req,
		Vec2 hitPos,
		IHitQueue& queue,
		const IMineralQuery& query,
		const IStatReader& stats,
		const IFeatureFlags& features) = 0;
};

class IOnKillEffect
{
public:
	virtual ~IOnKillEffect() = default;
	virtual void OnKill(
		const KillEvent& ev,
		IHitQueue& queue,
		const IMineralQuery& query,
		const IStatReader& stats,
		const IFeatureFlags& features) = 0;
};
