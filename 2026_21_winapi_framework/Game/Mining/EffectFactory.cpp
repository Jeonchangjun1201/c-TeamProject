#include "pch.h"
#include "Game/Mining/EffectFactory.h"
#include "Game/Mining/Effects/AreaEffect.h"
#include "Game/Mining/Effects/ChainEffect.h"
#include "Game/Mining/Effects/ResonanceEffect.h"

namespace EffectFactory
{
	EffectBundle Create(const IFeatureFlags& features)
	{
		EffectBundle bundle;

		if (features.Has(FeatureId::AreaBlast))
		{
			bundle.onHit.push_back(std::make_unique<AreaEffect>());
		}

		// Resonance minerals always resonate; ResonanceBurst enhances radius & damage inside ResonanceEffect.
		bundle.onKill.push_back(std::make_unique<ResonanceEffect>());

		if (features.Has(FeatureId::ChainLightning))
		{
			bundle.onKill.push_back(std::make_unique<ChainEffect>());
		}

		return bundle;
	}
}
