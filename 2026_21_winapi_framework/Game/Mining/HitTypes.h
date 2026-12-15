#pragma once
#include <cstdint>
#include "Vec2.h"
#include "Game/Common/GameTypes.h"

struct HitRequest
{
	Vec2 pos{};
	MineralHandle target{};
	float damage = 0.f;
	HitSource source = HitSource::Player;
	int depth = 0;
	bool isCrit = false;
};

struct KillEvent
{
	MineralHandle handle{};
	Vec2 pos{};
	MineralType type = MineralType::Stone;
	Currency currency = Currency::Ore;
	int64_t reward = 0;
	float damage = 0.f;
	HitSource source = HitSource::Player;
	int depth = 0;
	bool isCore = false;
	uint32_t coreBit = 0;
};

struct DamageEvent
{
	Vec2 pos{};
	float damage = 0.f;
	HitSource source = HitSource::Player;
	bool isCrit = false;
	bool killed = false;
};
