#pragma once
#include <array>
#include <cstdint>
#include "Game/Common/GameTypes.h"

struct CurrencyDef
{
	Currency id = Currency::Ore;
	const wchar_t* name = L"";
	const wchar_t* shortName = L"";
	uint8_t r = 255;
	uint8_t g = 255;
	uint8_t b = 255;
};

constexpr std::array<CurrencyDef, CURRENCY_COUNT> CURRENCY_TABLE = {{
	{ Currency::Ore,       L"ORE",        L"ORE",   255, 205,  95 },
	{ Currency::Crystal,   L"CRYSTAL",    L"CRY",   105, 235, 255 },
	{ Currency::CoreShard, L"CORE SHARD", L"SHARD", 255, 120, 110 },
}};

constexpr const CurrencyDef& GetCurrencyDef(Currency currency)
{
	return CURRENCY_TABLE[ToIndex(currency)];
}
