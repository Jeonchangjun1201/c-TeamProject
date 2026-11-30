#pragma once
#include <array>
#include <cstddef>
#include "Game/Common/GameTypes.h"

struct StageDef
{
	int stage = 1;
	const wchar_t* name = L"";
	int mineralsPerChunk = 18;
	float coreDistance = 560.f; // Radial distance from (0,0) where this layer's core is buried
	bool isFinalCore = false;
	float coreHp = 220.f;
	float hpScale = 1.0f;
	// Base weights at origin; distance from (0,0) dynamically shifts toward harder/rarer minerals
	std::array<float, ToIndex(MineralType::Count)> weights{};
};

constexpr std::array<StageDef, 5> STAGE_TABLE = {{
	{ 1, L"Layer 1: Outer Crust",    18,  480.f, false,  240.f, 1.0f, { 0.74f, 0.16f, 0.04f, 0.06f, 0.0f } },
	{ 2, L"Layer 2: Iron Mantle",    20,  720.f, false,  520.f, 1.6f, { 0.48f, 0.32f, 0.10f, 0.10f, 0.0f } },
	{ 3, L"Layer 3: Crystal Vein",   22,  980.f, false,  950.f, 2.5f, { 0.30f, 0.30f, 0.25f, 0.15f, 0.0f } },
	{ 4, L"Layer 4: Resonance Rift", 24, 1240.f, false, 1500.f, 3.8f, { 0.18f, 0.25f, 0.27f, 0.30f, 0.0f } },
	{ 5, L"Layer 5: THE CORE",       24, 1520.f, true,  2400.f, 5.2f, { 0.14f, 0.24f, 0.30f, 0.32f, 0.0f } },
}};

constexpr int MAX_STAGE = static_cast<int>(STAGE_TABLE.size());

constexpr const StageDef& GetStageDef(int stage)
{
	if (stage < 1) return STAGE_TABLE[0];
	if (stage > MAX_STAGE) return STAGE_TABLE[MAX_STAGE - 1];
	return STAGE_TABLE[static_cast<size_t>(stage - 1)];
}

inline const wchar_t* GetDepthZoneName(float distFromOrigin)
{
	if (distFromOrigin < 260.f)  return L"Surface Crust";
	if (distFromOrigin < 540.f)  return L"Iron Mantle";
	if (distFromOrigin < 860.f)  return L"Crystal Vein";
	if (distFromOrigin < 1220.f) return L"Resonance Rift";
	return L"Abyssal Core Zone";
}

inline float GetDepthRewardMultiplier(float distFromOrigin)
{
	return 1.f + (distFromOrigin / 320.f);
}

inline float GetDepthHpMultiplier(float distFromOrigin)
{
	const float tier = distFromOrigin / 260.f;
	return 1.f + tier * 0.55f + tier * tier * 0.14f;
}
