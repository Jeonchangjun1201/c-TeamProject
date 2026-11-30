#pragma once
#include <vector>
#include "Game/Mining/IHitEffect.h"

class AreaEffect final : public IOnHitEffect
{
public:
	void OnHit(
		const HitRequest& req,
		Vec2 hitPos,
		IHitQueue& queue,
		const IMineralQuery& query,
		const IStatReader& stats,
		const IFeatureFlags& features) override;

private:
	std::vector<MineralSample> m_scratch;
};
