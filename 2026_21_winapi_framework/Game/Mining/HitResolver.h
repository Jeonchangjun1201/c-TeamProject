#pragma once
#include "Game/Mining/Effects/AreaEffect.h"
#include "Game/Mining/Effects/ChainEffect.h"
#include "Game/Mining/Effects/ResonanceEffect.h"

class HitResolver
{
public:
	HitResolver(HitQueue& queue, MineralField& field, const StatSheet& stats, const FeatureSet& features);
	HitResult Resolve(const HitRequest& request);

private:
	HitQueue& m_queue;
	MineralField& m_field;
	const StatSheet& m_stats;
	const FeatureSet& m_features;
	AreaEffect m_area;
	ResonanceEffect m_resonance;
	ChainEffect m_chain;
};
