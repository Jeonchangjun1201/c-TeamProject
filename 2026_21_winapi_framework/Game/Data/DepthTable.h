#pragma once
#include <algorithm>
#include <array>
#include "Game/Data/MineralTable.h"

// 원점에서의 거리로 계층을 나눔. 멀수록 희귀 광물 비중이 커짐
struct DepthBand
{
	float distance = 0.f;                              // 이 계층이 시작되는 원점 거리
	const wchar_t* zoneName = L"";                     // 존 이름
	std::array<float, MINERAL_COUNT> weights{};        // 광물별 가중치 (Core는 항상 0)
};

// Core는 확률로 안 뽑고 이 거리에 하나만 고정으로 묻음
constexpr float CORE_BURIAL_DISTANCE = 1720.f;
constexpr float CORE_BURIAL_HP = 2800.f;

// 계층별 가중치 확률 = 자기 가중치 / 현재 계층 가중치 총합
constexpr std::array<DepthBand, 6> DEPTH_BANDS = {{
	{ 0.f,    L"Surface",  { 70, 22, 6, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
	{ 280.f,  L"Crust",    { 34, 26, 20, 10, 3, 1, 6, 0, 0, 0, 0, 0, 0, 0 } },
	{ 560.f,  L"Mantle",   { 10, 14, 18, 16, 12, 10, 10, 5, 3, 2, 0, 0, 0, 0 } },
	{ 920.f,  L"Vein",     { 2, 4, 8, 10, 14, 12, 8, 12, 10, 8, 3, 1, 0, 0 } },
	{ 1360.f, L"Rift",     { 0, 0, 2, 3, 7, 8, 5, 12, 13, 14, 12, 8, 4, 0 } },
	{ 1860.f, L"Abyss",    { 0, 0, 0, 1, 3, 4, 3, 8, 10, 12, 16, 18, 14, 0 } },
}};

// 원점~플레이어 거리를 받아서, 시작거리가 dist 이하인 계층 중 제일 깊은 걸 현재 계층으로 봄
inline const DepthBand& GetDepthBand(float dist)
{
	const DepthBand* band = &DEPTH_BANDS[0];
	for (const DepthBand& b : DEPTH_BANDS)
	{
		if (dist < b.distance) // 아직 이 계층까지는 안 도착 = 여기서 끊음
			break;
		band = &b;
	}
	return *band;
}

inline const wchar_t* GetDepthZoneName(float dist)
{
	return GetDepthBand(dist).zoneName; // Backdrop 링 강조용 이름
}

inline float GetDepthRewardMultiplier(float dist)
{
	return 1.f + std::max(0.f, dist) / 500.f; // 멀수록 보상 배수 증가
}

inline float GetDepthHpMultiplier(float dist)
{
	return 1.f + std::max(0.f, dist) / 400.f; // 멀수록 HP 배수 증가
}

// 거리로 계층 가중치 고르고, roll01(0~1)로 룰렛 돌려서 광물 하나 뽑음
inline MineralType RollMineralAtDistance(float distance, float roll01)
{
	const auto& weights = GetDepthBand(std::max(0.f, distance)).weights;

	float total = 0.f;
	for (float w : weights)
		total += w; // 가중치 총합
	if (total <= 0.f)
		return MineralType::Stone;

	// roll01 * total 위치를 앞에서부터 빼 나가다가 0 이하 되면 그 광물
	float cursor = std::clamp(roll01, 0.f, 0.9999f) * total;
	for (size_t i = 0; i < MINERAL_COUNT; ++i)
	{
		cursor -= weights[i];
		if (cursor <= 0.f)
			return MINERAL_TABLE[i].type;
	}
	return MineralType::Stone;
}
