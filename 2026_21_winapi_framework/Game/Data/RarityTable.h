#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"

struct RarityDef
{
	Rarity id = Rarity::Common;
	const wchar_t* name = L"";
	uint8_t r = 200;
	uint8_t g = 200;
	uint8_t b = 200;
	// Seconds of fuel returned per kill are FuelRefill * fuelRefillMult.
	float fuelRefillMult = 1.f;
	int lootOrbs = 2;
	int particles = 9;
	float shake = 0.f;
	float hitStop = 0.f;
	bool announce = false;
};

constexpr std::array<RarityDef, RARITY_COUNT> RARITY_TABLE = {{
	{ Rarity::Common,    L"COMMON",    160, 168, 180,  1.0f,  2,  9, 0.f,  0.f,   false },
	{ Rarity::Uncommon,  L"UNCOMMON",  110, 220, 130,  1.5f,  3, 11, 0.f,  0.f,   false },
	{ Rarity::Rare,      L"RARE",       90, 170, 255,  2.5f,  5, 16, 2.f,  0.f,   true  },
	{ Rarity::Epic,      L"EPIC",      190, 110, 255,  4.0f,  8, 24, 4.f,  0.03f, true  },
	{ Rarity::Legendary, L"LEGENDARY", 255, 170,  60,  7.0f, 12, 36, 6.f,  0.08f, true  },
	{ Rarity::Mythic,    L"MYTHIC",    255,  90,  90, 12.0f, 18, 56, 8.f,  0.14f, true  },
}};

constexpr const RarityDef& GetRarityDef(Rarity rarity)
{
	return RARITY_TABLE[ToIndex(rarity)];
}
