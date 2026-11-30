#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"

struct MineralDef
{
	MineralType type = MineralType::Stone;
	const wchar_t* name = L"";
	float hpMultiplier = 1.f;
	float radius = 8.f;
	Currency currency = Currency::Ore;
	int64_t baseReward = 1;
	uint8_t r = 160;
	uint8_t g = 160;
	uint8_t b = 160;
	const wchar_t* texKey = nullptr;
	bool isResonant = false;
	bool isCore = false;
};

constexpr std::array<MineralDef, ToIndex(MineralType::Count)> MINERAL_TABLE = {{
	{ MineralType::Stone,     L"Stone",     1.0f,  7.5f, Currency::Ore,       2,  145, 150, 160, nullptr, false, false },
	{ MineralType::Iron,      L"Iron",      2.4f,  9.5f, Currency::Ore,       6,  190, 130,  95, nullptr, false, false },
	{ MineralType::Crystal,   L"Crystal",   3.2f,  9.0f, Currency::Crystal,   2,   90, 210, 255, nullptr, false, false },
	{ MineralType::Resonance, L"Resonance", 1.8f,  8.5f, Currency::Ore,       5,  235, 110, 240, nullptr, true,  false },
	{ MineralType::Core,      L"CORE",     35.0f, 26.0f, Currency::CoreShard, 25, 255,  80,  60, nullptr, false, true  },
}};

constexpr const MineralDef& GetMineralDef(MineralType type)
{
	return MINERAL_TABLE[ToIndex(type)];
}
