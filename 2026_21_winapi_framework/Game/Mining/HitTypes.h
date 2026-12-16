#pragma once
#include <cstdint>
#include <optional>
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
};

struct HitResult
{
	bool applied = false;
	Vec2 hitPos{};
	float appliedDamage = 0.f;
	std::optional<KillEvent> kill;
};

struct MineralSample
{
	MineralHandle handle{};
	Vec2 pos{};
	float radius = 0.f;
};

struct PushOutResult
{
	Vec2 correction{};
	MineralHandle closestHit{};
	Vec2 hitPos{};
	bool collided = false;
};
