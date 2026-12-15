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
	FuelEfficiency,
	PressureShield,
	FuelRefill,
	RareLuck,
	DashCooldown,
	OverdriveDuration,
	ComboWindow,
	CrystalYield,
	ShardYield,
	OrbitCount,
	OrbitRadius,
	FieldRadius,
	ProjectileCount,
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
	RareScanner,
	OrbitGuardian,
	FlameField,
	Boomerang,
	OreRocket,
	MineField,
	Count
};

enum class Currency : uint8_t
{
	Ore = 0,
	Crystal,
	CoreShard,
	Count
};

// Saved as ordinals in the mineral codex. Append before Count; never reorder.
enum class MineralType : uint8_t
{
	Stone = 0,
	Copper,
	Iron,
	Silver,
	Gold,
	Crystal,
	Resonance,
	Emerald,
	Ruby,
	Sapphire,
	Mythril,
	Voidstone,
	Starheart,
	Core,
	Count
};

enum class Rarity : uint8_t
{
	Common = 0,
	Uncommon,
	Rare,
	Epic,
	Legendary,
	Mythic,
	Count
};

enum class HitSource : uint8_t
{
	Player = 0,
	Drone,
	Area,
	Chain,
	Resonance,
	Laser,
	Orbit,
	Flame,
	Boomerang,
	Rocket,
	Mine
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
constexpr size_t ToIndex(Rarity r) { return static_cast<size_t>(r); }

constexpr size_t MINERAL_COUNT = ToIndex(MineralType::Count);
constexpr size_t RARITY_COUNT = ToIndex(Rarity::Count);
constexpr size_t CURRENCY_COUNT = ToIndex(Currency::Count);
