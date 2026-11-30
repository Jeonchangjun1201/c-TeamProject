#pragma once
#include <cstddef>
#include <cstdint>

enum class StatId : uint8_t
{
	Damage = 0,
	FireRate,
	MoveSpeed,
	Range,
	CritChance,
	CritMultiplier,
	AreaRadius,
	AreaDamageRatio,
	ChainCount,
	ChainRange,
	ChainDecay,
	DroneCount,
	DroneDamageRatio,
	DroneSpeed,
	FuelCapacity,
	RewardMultiplier,
	Count
};

enum class FeatureId : uint8_t
{
	AreaBlast = 0,
	ChainLightning,
	ResonanceBurst,
	LaserBeam,
	Syn_ChainDrone,
	Syn_AreaChain,
	Count
};

enum class Currency : uint8_t
{
	Ore = 0,
	Crystal,
	CoreShard,
	Count
};

enum class MineralType : uint8_t
{
	Stone = 0,
	Iron,
	Crystal,
	Resonance,
	Core,
	Count
};

enum class HitSource : uint8_t
{
	Player = 0,
	Drone,
	Area,
	Chain,
	Resonance,
	Laser
};

struct MineralHandle
{
	uint32_t index = 0;
	uint32_t generation = 0;

	constexpr bool IsValid() const { return generation != 0; }
	constexpr bool operator==(const MineralHandle& other) const = default;
};

constexpr size_t ToIndex(StatId id) { return static_cast<size_t>(id); }
constexpr size_t ToIndex(FeatureId id) { return static_cast<size_t>(id); }
constexpr size_t ToIndex(Currency c) { return static_cast<size_t>(c); }
constexpr size_t ToIndex(MineralType m) { return static_cast<size_t>(m); }
