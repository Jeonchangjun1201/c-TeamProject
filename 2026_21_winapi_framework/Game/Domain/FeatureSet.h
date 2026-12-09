#pragma once
#include <bitset>
#include "Game/Domain/Interfaces.h"

class FeatureSet final : public IFeatureFlags
{
public:
	void Set(FeatureId id, bool enabled = true)
	{
		m_bits.set(ToIndex(id), enabled);
	}

	bool Has(FeatureId id) const override
	{
		return m_bits.test(ToIndex(id));
	}	

	void Reset() { m_bits.reset(); }

private:
	std::bitset<ToIndex(FeatureId::Count)> m_bits{};
};
