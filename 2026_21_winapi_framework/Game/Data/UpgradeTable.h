#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "Game/Common/GameTypes.h"

// To add a skill: 1) add its id here  2) add one row to UPGRADE_TABLE in the same order
enum class UpgradeId : uint8_t
{
	// Drill branch (left)
	DrillPower = 0,
	FireRate,
	MoveSpeed,
	HeavyBit,
	BoreTempo,
	ImpactLens,
	// Crit branch (right)
	CritModule,
	OreRefinery,
	CrystalSieve,
	// Beam branch (top)
	LaserBeam,
	BeamFocus,
	IonLens,

	Count
};

constexpr size_t UPGRADE_COUNT = static_cast<size_t>(UpgradeId::Count);
constexpr size_t ToIndex(UpgradeId id) { return static_cast<size_t>(id); }

// Tree center and orbit radii. Angle 0 points right; positive angles run clockwise (screen Y grows down).
constexpr float SKILL_TREE_ANCHOR_X = 340.f;
constexpr float SKILL_TREE_ANCHOR_Y = 184.f;
constexpr float SKILL_ORBIT_INNER = 52.f;
constexpr float SKILL_ORBIT_MANTLE = 90.f;
constexpr float SKILL_ORBIT_CRUST = 124.f;
constexpr float SKILL_ORBIT_RIM = 142.f;
constexpr float SKILL_NODE_RADIUS = 10.f;

// Stat gained per level. stat == Count means "no bonus".
struct StatBonus
{
	StatId stat = StatId::Count;
	float flat = 0.f;
	float percent = 0.f;
};

struct UpgradeDef
{
	UpgradeId id = UpgradeId::DrillPower;
	const wchar_t* name = L"";
	UpgradeId parent = UpgradeId::Count;   // Count = no parent (unlocked from the start)

	int maxLevel = 5;
	Currency currency = Currency::Ore;
	int64_t baseCost = 10;
	float growthRate = 1.6f;

	float orbitRadius = 0.f;
	float angleDeg = 0.f;

	StatBonus bonus1{};
	StatBonus bonus2{};
	FeatureId feature = FeatureId::Count;  // Count = unlocks no feature
};

constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{
	// ---------- Drill branch ----------
	{ .id = UpgradeId::DrillPower, .name = L"Drill Head",
	  .maxLevel = 8, .currency = Currency::Ore, .baseCost = 12, .growthRate = 1.55f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 169.f,
	  .bonus1 = { StatId::Damage, 5.f, 0.08f } },

	{ .id = UpgradeId::FireRate, .name = L"Mining Rate", .parent = UpgradeId::DrillPower,
	  .maxLevel = 6, .currency = Currency::Ore, .baseCost = 16, .growthRate = 1.6f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 183.f,
	  .bonus1 = { StatId::FireRate, 0.7f } },

	{ .id = UpgradeId::MoveSpeed, .name = L"Thrusters", .parent = UpgradeId::DrillPower,
	  .maxLevel = 5, .currency = Currency::Ore, .baseCost = 18, .growthRate = 1.6f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 197.f,
	  .bonus1 = { StatId::MoveSpeed, 22.f } },

	{ .id = UpgradeId::HeavyBit, .name = L"Heavy Bit", .parent = UpgradeId::DrillPower,
	  .maxLevel = 6, .currency = Currency::Ore, .baseCost = 22, .growthRate = 1.6f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 155.f,
	  .bonus1 = { StatId::Damage, 7.f } },

	{ .id = UpgradeId::BoreTempo, .name = L"Bore Tempo", .parent = UpgradeId::HeavyBit,
	  .maxLevel = 5, .currency = Currency::Ore, .baseCost = 24, .growthRate = 1.62f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 155.f,
	  .bonus1 = { StatId::FireRate, 0.5f } },

	{ .id = UpgradeId::ImpactLens, .name = L"Impact Lens", .parent = UpgradeId::BoreTempo,
	  .maxLevel = 5, .currency = Currency::Crystal, .baseCost = 4, .growthRate = 1.8f,
	  .orbitRadius = SKILL_ORBIT_INNER, .angleDeg = 155.f,
	  .bonus1 = { StatId::CritChance, 0.05f } },

	// ---------- Crit branch ----------
	{ .id = UpgradeId::CritModule, .name = L"Crit Lens", .parent = UpgradeId::DrillPower,
	  .maxLevel = 5, .currency = Currency::Ore, .baseCost = 26, .growthRate = 1.68f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 22.f,
	  .bonus1 = { StatId::CritChance, 0.06f },
	  .bonus2 = { StatId::CritMultiplier, 0.2f } },

	{ .id = UpgradeId::OreRefinery, .name = L"Refinery", .parent = UpgradeId::CritModule,
	  .maxLevel = 5, .currency = Currency::Ore, .baseCost = 40, .growthRate = 1.75f,
	  .orbitRadius = SKILL_ORBIT_INNER, .angleDeg = 11.2f,
	  .bonus1 = { StatId::RewardMultiplier, 0.f, 0.18f } },

	{ .id = UpgradeId::CrystalSieve, .name = L"Crystal Sieve", .parent = UpgradeId::CritModule,
	  .maxLevel = 5, .currency = Currency::Crystal, .baseCost = 5, .growthRate = 1.8f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 33.7f,
	  .bonus1 = { StatId::CrystalYield, 0.15f } },

	// ---------- Beam branch ----------
	{ .id = UpgradeId::LaserBeam, .name = L"Core Beam", .parent = UpgradeId::FireRate,
	  .maxLevel = 1, .currency = Currency::Crystal, .baseCost = 6, .growthRate = 2.f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = -94.2f,
	  .bonus1 = { StatId::Range, 24.f },
	  .feature = FeatureId::LaserBeam },

	{ .id = UpgradeId::BeamFocus, .name = L"Beam Focus", .parent = UpgradeId::LaserBeam,
	  .maxLevel = 4, .currency = Currency::Crystal, .baseCost = 5, .growthRate = 1.8f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = -76.3f,
	  .bonus1 = { StatId::Range, 18.f } },

	{ .id = UpgradeId::IonLens, .name = L"Ion Lens", .parent = UpgradeId::LaserBeam,
	  .maxLevel = 4, .currency = Currency::Crystal, .baseCost = 7, .growthRate = 1.85f,
	  .orbitRadius = SKILL_ORBIT_INNER, .angleDeg = -98.8f,
	  .bonus1 = { StatId::Range, 12.f },
	  .bonus2 = { StatId::Damage, 4.f } },
}};

// Compile error if the rows drift out of enum order.
constexpr bool IsUpgradeTableInOrder()
{
	for (size_t i = 0; i < UPGRADE_COUNT; ++i)
	{
		if (ToIndex(UPGRADE_TABLE[i].id) != i)
			return false;
	}
	return true;
}
static_assert(IsUpgradeTableInOrder(), "UPGRADE_TABLE rows must follow UpgradeId order");

constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[ToIndex(id)];
}

constexpr bool HasParent(const UpgradeDef& def)
{
	return def.parent != UpgradeId::Count;
}
