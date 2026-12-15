#pragma once
#include <algorithm>
#include <array>
<<<<<<< Updated upstream
#include <cmath>
=======
#include <functional>
>>>>>>> Stashed changes
#include "Game/Data/MineralTable.h"
#include "Game/Data/UpgradeTable.h"

<<<<<<< Updated upstream
// One infinite strata. Weights are relative spawn odds at that distance from the origin.
// Past the last band the mix keeps sliding toward mythic ore; the map itself does not end.
=======
>>>>>>> Stashed changes
struct DepthBand
{
	float distance = 0.f;
	const wchar_t* zoneName = L"";
<<<<<<< Updated upstream
	// Parallel to MineralType. Core stays 0 so it is never rolled.
	std::array<float, MINERAL_COUNT> weights{};
};

constexpr float CORE_BURIAL_DISTANCE = 1720.f;
constexpr float CORE_BURIAL_HP = 3600.f;

constexpr std::array<DepthBand, 6> DEPTH_BANDS = {{
	{ 0.f,    L"Surface",  { 62, 28, 8, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ 280.f,  L"Crust",    { 26, 24, 22, 14, 4, 2, 8, 0, 0, 0, 0, 0, 0, 0 } },
	{ 560.f,  L"Mantle",   { 6, 10, 16, 16, 14, 12, 10, 6, 4, 2, 0, 0, 0, 0 } },
	{ 920.f,  L"Vein",     { 1, 2, 6, 8, 12, 14, 8, 12, 10, 8, 4, 1, 0, 0 } },
	{ 1360.f, L"Rift",     { 0, 0, 1, 2, 6, 8, 5, 12, 12, 14, 12, 8, 4, 0 } },
	{ 1860.f, L"Abyss",    { 0, 0, 0, 0, 2, 4, 3, 8, 10, 12, 16, 16, 12, 0 } },
}};

inline const wchar_t* GetDepthZoneName(float distFromOrigin)
=======
	std::array<float, MINERAL_COUNT> weights{};
	UpgradeId requiredUpgrade = UpgradeId::Count;
	int requiredLevel = 1;
};

constexpr float CORE_BURIAL_DISTANCE = 2100.f;
constexpr float CORE_BURIAL_HP = 2800.f;
constexpr float MINERAL_SIZE_DIST_K = 800.f;
constexpr float MINERAL_SIZE_CAP = 2.6f;

constexpr std::array<DepthBand, 6> DEPTH_BANDS = {{
	{ .distance = 0.f,    .zoneName = L"지표",
	  .weights = { 70, 22, 6, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ .distance = 280.f,  .zoneName = L"지각",
	  .weights = { 34, 26, 20, 10, 3, 1, 6, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ .distance = 560.f,  .zoneName = L"맨틀",
	  .weights = { 10, 14, 18, 16, 12, 10, 10, 5, 3, 2, 0, 0, 0, 0, 0 },
	  .requiredUpgrade = UpgradeId::DrillPower, .requiredLevel = 1 },
	{ .distance = 920.f,  .zoneName = L"광맥",
	  .weights = { 2, 4, 8, 10, 14, 12, 8, 12, 10, 8, 3, 1, 0, 0, 0 },
	  .requiredUpgrade = UpgradeId::CritModule, .requiredLevel = 1 },
	{ .distance = 1360.f, .zoneName = L"균열",
	  .weights = { 0, 0, 2, 3, 7, 8, 5, 12, 13, 14, 12, 8, 4, 0, 0 },
	  .requiredUpgrade = UpgradeId::LaserBeam, .requiredLevel = 1 },
	{ .distance = 1860.f, .zoneName = L"심연",
	  .weights = { 0, 0, 0, 1, 3, 4, 3, 8, 10, 12, 16, 18, 14, 0, 0 },
	  .requiredUpgrade = UpgradeId::BeamFocus, .requiredLevel = 1 },
}};

inline const DepthBand& GetDepthBand(float dist)
>>>>>>> Stashed changes
{
	const wchar_t* name = DEPTH_BANDS[0].zoneName;
	for (const DepthBand& band : DEPTH_BANDS)
	{
<<<<<<< Updated upstream
		if (distFromOrigin + 0.01f < band.distance)
=======
		if (dist < b.distance)
>>>>>>> Stashed changes
			break;
		name = band.zoneName;
	}
	if (distFromOrigin >= DEPTH_BANDS.back().distance + 700.f)
		return L"Deep Abyss";
	return name;
}

inline float GetDepthRewardMultiplier(float distFromOrigin)
{
<<<<<<< Updated upstream
	return 1.f + std::max(0.f, distFromOrigin) / 340.f;
=======
	return GetDepthBand(dist).zoneName;
>>>>>>> Stashed changes
}

inline float GetDepthHpMultiplier(float distFromOrigin)
{
<<<<<<< Updated upstream
	const float tier = std::max(0.f, distFromOrigin) / 300.f;
	return 1.f + tier * 0.65f + tier * tier * 0.18f;
=======
	return 1.f + std::max(0.f, dist) / 900.f;
>>>>>>> Stashed changes
}

// efficiency is a multiplier (base 1). shield is a 0..0.8 reduction of depth pressure.
inline float FuelDrainPerSecond(float distance, float efficiency, float shield, float overdriveScale)
{
<<<<<<< Updated upstream
	const float eff = std::max(0.35f, efficiency);
	const float gate = std::max(0.f, distance - 200.f);
	const float pressure = std::pow(gate / 480.f, 1.3f);
	const float shieldK = std::clamp(shield, 0.f, 0.8f);
	const float drain = (1.f + pressure * (1.f - shieldK)) / eff;
	return std::max(0.3f, drain) * std::max(0.25f, overdriveScale);
}

inline MineralType RollMineralAtDistance(float distance, float rareLuck, float roll01)
=======
	return 1.f + std::max(0.f, dist) / 400.f;
}

inline float GetDistanceSizeScale(float dist)
{
	return std::min(MINERAL_SIZE_CAP, 1.f + std::max(0.f, dist) / MINERAL_SIZE_DIST_K);
}

inline float GetDepthGateDistance(const std::function<int(UpgradeId)>& getLevel)
{
	for (const DepthBand& band : DEPTH_BANDS)
	{
		if (band.requiredUpgrade == UpgradeId::Count)
			continue;
		if (getLevel(band.requiredUpgrade) < band.requiredLevel)
			return band.distance;
	}
	return 99999.f;
}

inline const DepthBand* GetLockedDepthBand(const std::function<int(UpgradeId)>& getLevel)
{
	for (const DepthBand& band : DEPTH_BANDS)
	{
		if (band.requiredUpgrade == UpgradeId::Count)
			continue;
		if (getLevel(band.requiredUpgrade) < band.requiredLevel)
			return &band;
	}
	return nullptr;
}

inline MineralType RollMineralAtDistance(float distance, float roll01)
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
	for (float w : blended)
		total += std::max(0.f, w);
=======
	for (float w : weights)
		total += w;
>>>>>>> Stashed changes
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
