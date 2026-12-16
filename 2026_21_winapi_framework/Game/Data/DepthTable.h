#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include "Game/Data/MineralTable.h"

// One infinite strata. Weights are relative spawn odds at that distance from the origin.
// Past the last band the mix keeps sliding toward mythic ore; the map itself does not end.
struct DepthBand
{
	float distance = 0.f;
	const wchar_t* zoneName = L"";
	// Parallel to MineralType. Core stays 0 so it is never rolled.
	std::array<float, MINERAL_COUNT> weights{};
};

constexpr float CORE_BURIAL_DISTANCE = 2950.f;
constexpr float CORE_BURIAL_HP = 3600.f;

constexpr std::array<DepthBand, 6> DEPTH_BANDS = {{
	{ 0.f,    L"표층",  { 62, 28, 8, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ 280.f,  L"지각",    { 26, 24, 22, 14, 4, 2, 8, 0, 0, 0, 0, 0, 0, 0 } },
	{ 560.f,  L"맨틀",   { 6, 10, 16, 16, 14, 12, 10, 6, 4, 2, 0, 0, 0, 0 } },
	{ 920.f,  L"광맥",     { 1, 2, 6, 8, 12, 14, 8, 12, 10, 8, 4, 1, 0, 0 } },
	{ 1360.f, L"균열",     { 0, 0, 1, 2, 6, 8, 5, 12, 12, 14, 12, 8, 4, 0 } },
	{ 1860.f, L"심연",    { 0, 0, 0, 0, 2, 4, 3, 8, 10, 12, 16, 16, 12, 0 } },
}};

inline int ZoneIndex(float distance)
{
	int zone = 0;
	for (const auto& band : DEPTH_BANDS)
		if (distance >= band.distance) ++zone;
	return distance >= DEPTH_BANDS.back().distance + 700.f ? int(DEPTH_BANDS.size()) : std::max(0,zone-1);
}

inline const wchar_t* ZoneName(int zone)
{
	return zone == int(DEPTH_BANDS.size()) ? L"심연 하층" : DEPTH_BANDS[zone].zoneName;
}

inline const wchar_t* GetDepthZoneName(float distance) { return ZoneName(ZoneIndex(distance)); }

inline float GetDepthRewardMultiplier(float distFromOrigin)
{
	return 1.f + std::max(0.f, distFromOrigin) / 340.f;
}

inline float GetDepthHpMultiplier(float distFromOrigin)
{
	const float tier = std::max(0.f, distFromOrigin) / 420.f;
	return 1.f + tier * 0.65f + tier * tier * 0.18f;
}

// efficiency is a multiplier (base 1). shield is a 0..0.8 reduction of depth pressure.
inline float FuelDrainPerSecond(float distance, float efficiency, float shield, float overdriveScale)
{
	const float eff = std::max(0.35f, efficiency);
	const float gate = std::max(0.f, distance - 200.f);
	const float pressure = std::pow(gate / 740.f, 1.3f);
	const float shieldK = std::clamp(shield, 0.f, 0.8f);
	const float drain = (1.f + pressure * (1.f - shieldK)) / eff;
	return std::max(0.3f, drain) * std::max(0.25f, overdriveScale);
}

inline MineralType RollMineralAtDistance(float distance, float rareLuck, float roll01)
{
	const float luck = std::clamp(rareLuck, 0.f, 2.5f);
	const float sample = std::max(0.f, distance) * (1.f + luck * 0.7f) + luck * 180.f;

	std::array<float, MINERAL_COUNT> blended{};
	if (sample <= DEPTH_BANDS.front().distance)
	{
		blended = DEPTH_BANDS.front().weights;
	}
	else if (sample >= DEPTH_BANDS.back().distance)
	{
		blended = DEPTH_BANDS.back().weights;
		const float extra = std::clamp((sample - DEPTH_BANDS.back().distance) / 1100.f, 0.f, 1.f);
		for (size_t i = 0; i < MINERAL_COUNT; ++i)
		{
			const Rarity rarity = MINERAL_TABLE[i].rarity;
			if (MINERAL_TABLE[i].isCore)
			{
				blended[i] = 0.f;
				continue;
			}
			if (ToIndex(rarity) <= ToIndex(Rarity::Uncommon))
				blended[i] *= (1.f - extra);
			else if (ToIndex(rarity) >= ToIndex(Rarity::Legendary))
				blended[i] *= (1.f + extra * 1.4f);
		}
	}
	else
	{
		size_t hi = 1;
		while (hi + 1 < DEPTH_BANDS.size() && DEPTH_BANDS[hi].distance < sample)
			++hi;
		const DepthBand& a = DEPTH_BANDS[hi - 1];
		const DepthBand& b = DEPTH_BANDS[hi];
		const float span = std::max(1.f, b.distance - a.distance);
		const float t = std::clamp((sample - a.distance) / span, 0.f, 1.f);
		for (size_t i = 0; i < MINERAL_COUNT; ++i)
			blended[i] = a.weights[i] + (b.weights[i] - a.weights[i]) * t;
	}

	for (size_t i = 0; i < MINERAL_COUNT; ++i)
	{
		if (MINERAL_TABLE[i].isCore)
		{
			blended[i] = 0.f;
			continue;
		}
		const float rarityBonus = 1.f + luck * static_cast<float>(ToIndex(MINERAL_TABLE[i].rarity)) * 0.28f;
		blended[i] *= rarityBonus;
	}

	float total = 0.f;
	for (float w : blended)
		total += std::max(0.f, w);
	if (total <= 0.f)
		return MineralType::Stone;

	float cursor = std::clamp(roll01, 0.f, 0.9999f) * total;
	for (size_t i = 0; i < MINERAL_COUNT; ++i)
	{
		cursor -= std::max(0.f, blended[i]);
		if (cursor <= 0.f)
			return MINERAL_TABLE[i].type;
	}
	return MineralType::Stone;
}
