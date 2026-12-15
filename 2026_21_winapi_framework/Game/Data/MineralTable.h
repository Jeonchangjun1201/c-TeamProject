#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"

struct MineralDef
{
	MineralType type = MineralType::Stone;
	const wchar_t* name = L"";
	Rarity rarity = Rarity::Common;
	float hpMultiplier = 1.f;
	float radius = 8.f;
	Currency currency = Currency::Ore;
	int64_t baseReward = 1;
	uint8_t r = 160;
	uint8_t g = 160;
	uint8_t b = 160;
	// Breaking it triggers the resonance blast chain.
	bool isResonant = false;
	// The buried deep core. Never rolled by DepthTable.
	bool isCore = false;
};

// Spawn odds live in DepthTable.h; this table only describes what a mineral is.
constexpr std::array<MineralDef, MINERAL_COUNT> MINERAL_TABLE = {{
	{ MineralType::Stone,     L"Stone",     Rarity::Common,     1.0f,  7.5f, Currency::Ore,        2, 145, 150, 160, false, false },
	{ MineralType::Copper,    L"Copper",    Rarity::Common,     1.4f,  8.0f, Currency::Ore,        4, 215, 125,  80, false, false },
	{ MineralType::Iron,      L"Iron",      Rarity::Uncommon,   2.4f,  9.0f, Currency::Ore,        7, 175, 150, 135, false, false },
	{ MineralType::Silver,    L"Silver",    Rarity::Uncommon,   3.0f,  9.0f, Currency::Ore,       12, 215, 225, 235, false, false },
	{ MineralType::Gold,      L"Gold",      Rarity::Rare,       4.2f,  9.5f, Currency::Ore,       30, 255, 205,  60, false, false },
	{ MineralType::Crystal,   L"Crystal",   Rarity::Rare,       3.6f,  9.0f, Currency::Crystal,    2,  90, 210, 255, false, false },
	{ MineralType::Resonance, L"Resonance", Rarity::Uncommon,   1.8f,  8.5f, Currency::Ore,        6, 235, 110, 240, true,  false },
	{ MineralType::Emerald,   L"Emerald",   Rarity::Epic,       5.5f, 10.0f, Currency::Crystal,    5,  70, 225, 130, false, false },
	{ MineralType::Ruby,      L"Ruby",      Rarity::Epic,       6.5f, 10.0f, Currency::Crystal,    7, 235,  60,  85, false, false },
	{ MineralType::Sapphire,  L"Sapphire",  Rarity::Epic,       7.5f, 10.5f, Currency::Crystal,    9,  70, 110, 245, false, false },
	{ MineralType::Mythril,   L"Mythril",   Rarity::Legendary, 11.0f, 11.0f, Currency::CoreShard,  1, 150, 255, 230, false, false },
	{ MineralType::Voidstone, L"Voidstone", Rarity::Legendary, 14.0f, 11.5f, Currency::CoreShard,  2, 120,  70, 190, false, false },
	{ MineralType::Starheart, L"Starheart", Rarity::Mythic,    22.0f, 13.0f, Currency::CoreShard,  6, 255, 240, 170, false, false },
	{ MineralType::Core,      L"Deep Core", Rarity::Mythic,     1.0f, 22.0f, Currency::CoreShard, 40, 255, 120,  70, false, true  },
}};

constexpr bool ValidateMineralTable()
{
	for (size_t i = 0; i < MINERAL_TABLE.size(); ++i)
	{
		if (ToIndex(MINERAL_TABLE[i].type) != i)
			return false;
	}
	return true;
}
static_assert(ValidateMineralTable(), "MINERAL_TABLE rows must follow MineralType order");

constexpr const MineralDef& GetMineralDef(MineralType type)
{
	return MINERAL_TABLE[ToIndex(type)];
}
