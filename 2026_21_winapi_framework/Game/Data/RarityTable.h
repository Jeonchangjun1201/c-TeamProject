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
	int particles = 9;
};

constexpr std::array<RarityDef, RARITY_COUNT> RARITY_TABLE = {{
	{ Rarity::Common,    L"일반",    160, 168, 180,  1.0f, 9 },
	{ Rarity::Uncommon,  L"고급",  110, 220, 130,  1.5f, 11 },
	{ Rarity::Rare,      L"희귀",       90, 170, 255,  2.5f, 16 },
	{ Rarity::Epic,      L"영웅",      190, 110, 255,  4.0f, 24 },
	{ Rarity::Legendary, L"전설", 255, 170,  60,  7.0f, 36 },
	{ Rarity::Mythic,    L"신화",    255,  90,  90, 12.0f, 56 },
}};

constexpr const RarityDef& GetRarityDef(Rarity rarity)
{
	return RARITY_TABLE[ToIndex(rarity)];
}
