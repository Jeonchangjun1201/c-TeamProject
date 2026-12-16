#pragma once
#include <bit>
#include <array>
#include "Game/Common/GameTypes.h"

struct CoreCollection
{
	static constexpr std::array Names{ L"드릴", L"회전", L"전격", L"드론" };
	static constexpr size_t Count = Names.size() * RARITY_COUNT;
	static_assert(Count < 32);
	static constexpr uint32_t All = (1u << Count) - 1;
	static constexpr uint32_t Bit(size_t tier, size_t family)
	{
		return 1u << (tier * Names.size() + family);
	}

	uint32_t known = 0;
	uint32_t found = 0;
	bool Record(uint32_t entry)
	{
		if (!std::has_single_bit(entry) || !(entry & All) || ((known | found) & entry))
			return false;
		found |= entry;
		return true;
	}
};
