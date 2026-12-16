#include "pch.h"
#include "Game/Mining/HitResolver.h"
#include "Game/Domain/FeatureSet.h"
#include "Game/World/MineralField.h"

HitResolver::HitResolver(HitQueue& queue, MineralField& field, const StatSheet& stats, const FeatureSet& features)
	: m_queue(queue), m_field(field), m_stats(stats), m_features(features)
{
}

HitResult HitResolver::Resolve(const HitRequest& request)
{
	HitResult result = m_field.ApplyHit(request);
	if (!result.applied)
		return result;

	if (m_features.Has(FeatureId::AreaBlast))
		m_area.OnHit(request, result.hitPos, m_queue, m_field, m_stats, m_features);

	if (result.kill)
	{
		m_resonance.OnKill(*result.kill, m_queue, m_field, m_stats, m_features);
		if (m_features.Has(FeatureId::ChainLightning))
			m_chain.OnKill(*result.kill, m_queue, m_field, m_stats, m_features);
	}
	return result;
}
