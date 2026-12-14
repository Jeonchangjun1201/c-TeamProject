#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include "Game/Data/MineralTable.h"

// 원점에서의 거리로 맵 계층을 나눈다. 맵 끝은 없고, 멀수록 희귀 광물 비중이 커진다.
struct DepthBand
{
	float distance = 0.f;              // 이 계층이 시작되는 원점 거리
	const wchar_t* zoneName = L"";    // HUD / 링 강조에 쓰는 존 이름
	// MineralType 순서와 같은 광물별 가중치. Core는 항상 0 (확률 굴림에서 제외)
	std::array<float, MINERAL_COUNT> weights{};
};

// Deep Core는 가중치 테이블로 안 뽑고, 이 거리에 하나만 묻는다
constexpr float CORE_BURIAL_DISTANCE = 1720.f;
constexpr float CORE_BURIAL_HP = 2800.f;

// 계층별 광물 가중치. 확률 = 자기 가중치 / 그 계층 가중치 총합
// 순서: Stone Copper Iron Silver Gold Crystal Resonance Emerald Ruby Sapphire Mythril Voidstone Starheart Core
constexpr std::array<DepthBand, 6> DEPTH_BANDS = {{
	{ 0.f,    L"Surface",  { 70, 22, 6, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ 280.f,  L"Crust",    { 34, 26, 20, 10, 3, 1, 6, 0, 0, 0, 0, 0, 0, 0 } },
	{ 560.f,  L"Mantle",   { 10, 14, 18, 16, 12, 10, 10, 5, 3, 2, 0, 0, 0, 0 } },
	{ 920.f,  L"Vein",     { 2, 4, 8, 10, 14, 12, 8, 12, 10, 8, 3, 1, 0, 0 } },
	{ 1360.f, L"Rift",     { 0, 0, 2, 3, 7, 8, 5, 12, 13, 14, 12, 8, 4, 0 } },
	{ 1860.f, L"Abyss",    { 0, 0, 0, 1, 3, 4, 3, 8, 10, 12, 16, 18, 14, 0 } },
}};

// 현재 거리가 속한 존 이름. Backdrop 링 강조에도 쓴다
inline const wchar_t* GetDepthZoneName(float distFromOrigin)
{
	const wchar_t* name = DEPTH_BANDS[0].zoneName;
	for (const DepthBand& band : DEPTH_BANDS)
	{
		if (distFromOrigin + 0.01f < band.distance)
			break;
		name = band.zoneName;
	}
	if (distFromOrigin >= DEPTH_BANDS.back().distance + 700.f)
		return L"Deep Abyss";
	return name;
}

// 멀수록 보상 배수 증가
inline float GetDepthRewardMultiplier(float distFromOrigin)
{
	return 1.f + std::max(0.f, distFromOrigin) / 380.f + std::pow(std::max(0.f, distFromOrigin) / 1400.f, 1.6f);
}

// 멀수록 HP 배수 증가
inline float GetDepthHpMultiplier(float distFromOrigin)
{
	const float tier = std::max(0.f, distFromOrigin) / 320.f;
	return 1.f + tier * 0.55f + tier * tier * 0.22f;
}

// 거리/효율/실드에 따른 연료 소모 (현재 런 루프에는 미연결)
inline float FuelDrainPerSecond(float distance, float efficiency, float shield, float overdriveScale)
{
	const float eff = std::max(0.35f, efficiency);
	const float gate = std::max(0.f, distance - 200.f);
	const float pressure = std::pow(gate / 480.f, 1.3f);
	const float shieldK = std::clamp(shield, 0.f, 0.8f);
	const float drain = (1.f + pressure * (1.f - shieldK)) / eff;
	return std::max(0.3f, drain) * std::max(0.25f, overdriveScale);
}

// 거리로 계층 가중치를 고르고, 총합으로 나눠 하나의 광물 타입을 뽑는다
// roll01: 0~1 난수. luck이 있으면 샘플 거리/희귀 비중을 살짝 밀어 준다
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
		// 마지막 계층 너머: 흔한 광물 줄이고 전설급 비중을 더 올린다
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
		// 두 계층 사이면 앞뒤 가중치를 보간해서 자연스럽게 이어준다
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
			blended[i] = 0.f; // Core는 여기서 절대 안 뽑힘
			continue;
		}
		const float rarityBonus = 1.f + luck * static_cast<float>(ToIndex(MINERAL_TABLE[i].rarity)) * 0.28f;
		blended[i] *= rarityBonus;
	}

	// 가중치 총합으로 나눠 100%처럼 쓰고, roll01 위치에 걸린 광물을 고른다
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
