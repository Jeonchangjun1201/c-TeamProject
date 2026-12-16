#pragma once
#include <bitset>
#include "Game/Common/GameTypes.h"

class FeatureSet
{
public:
	void Set(FeatureId id, bool enabled = true)
	{
		m_bits.set(ToIndex(id), enabled);
	}

	bool Has(FeatureId id) const
	{
		return m_bits.test(ToIndex(id));
	}

private:
	std::bitset<ToIndex(FeatureId::Count)> m_bits{};
};
