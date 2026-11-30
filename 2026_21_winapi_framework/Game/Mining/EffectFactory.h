#pragma once
#include <memory>
#include <vector>
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitEffect.h"

struct EffectBundle
{
	std::vector<std::unique_ptr<IOnHitEffect>> onHit;
	std::vector<std::unique_ptr<IOnKillEffect>> onKill;
};

namespace EffectFactory
{
	EffectBundle Create(const IFeatureFlags& features);
}
