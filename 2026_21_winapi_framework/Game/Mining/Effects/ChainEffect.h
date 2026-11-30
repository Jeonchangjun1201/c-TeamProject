#pragma once
#include <vector>
#include "Game/Mining/IHitEffect.h"

class ChainEffect final : public IOnKillEffect
{
public:
	void OnKill(
		const KillEvent& ev,
		IHitQueue& queue,
		const IMineralQuery& query,
		const IStatReader& stats,
		const IFeatureFlags& features) override;

private:
	std::vector<MineralSample> m_scratch;
};
