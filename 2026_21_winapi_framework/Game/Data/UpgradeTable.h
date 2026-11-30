#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "Game/Common/GameTypes.h"

enum class UpgradeId : uint8_t
{
	DrillPower = 0,
	FireRate,
	MoveSpeed,
	FuelTank,
	AreaBlast,
	ChainLightning,
	ResonanceAmp,
	LaserBeam,
	SynAreaChain,
	DroneBay,
	DroneOverclock,
	SynChainDrone,
	CritModule,
	OreRefinery,
	Count
};

constexpr size_t UPGRADE_COUNT = static_cast<size_t>(UpgradeId::Count);

struct UpgradeDef
{
	UpgradeId id = UpgradeId::DrillPower;
	const wchar_t* name = L"";
	const wchar_t* desc = L"";
	int parentIndex = -1; // -1 = root
	int maxLevel = 5;
	Currency currency = Currency::Ore;
	int64_t baseCost = 10;
	float growthRate = 1.6f;

	// SkillTreeView layout coordinates (logical 640x360 space)
	float uiX = 0.f;
	float uiY = 0.f;

	// Primary stat modifier per level
	bool hasStat = false;
	StatId stat = StatId::Damage;
	float flatPerLevel = 0.f;
	float addPctPerLevel = 0.f;

	// Optional secondary stat modifier per level
	bool hasStat2 = false;
	StatId stat2 = StatId::Damage;
	float flatPerLevel2 = 0.f;
	float addPctPerLevel2 = 0.f;

	// Optional feature unlocked at level >= 1
	bool unlocksFeature = false;
	FeatureId feature = FeatureId::AreaBlast;
};

constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{
	// Root
	{ UpgradeId::DrillPower,     L"Drill",     L"+5 DMG",          -1, 10, Currency::Ore,      10, 1.55f, 320.f,  74.f,
	  true, StatId::Damage, 5.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	// Left branch: Speed & Fuel
	{ UpgradeId::FireRate,       L"Overdrive", L"+1.0/s Fire",      0,  6, Currency::Ore,      18, 1.65f, 195.f, 128.f,
	  true, StatId::FireRate, 1.0f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::MoveSpeed,      L"Thruster",  L"+28 Speed",        1,  5, Currency::Ore,      22, 1.60f, 110.f, 186.f,
	  true, StatId::MoveSpeed, 28.f, 0.f, true, StatId::Range, 10.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FuelTank,       L"Fuel Cell", L"+6s Fuel",         1,  6, Currency::Ore,      25, 1.65f, 195.f, 186.f,
	  true, StatId::FuelCapacity, 6.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	// Center branch: AoE / Chain / Resonance / Laser / Synergy
	{ UpgradeId::AreaBlast,      L"Shockwave", L"Unlock AoE",       0,  5, Currency::Ore,      30, 1.75f, 285.f, 128.f,
	  true, StatId::AreaRadius, 12.f, 0.f, true, StatId::AreaDamageRatio, 0.12f, 0.f, true, FeatureId::AreaBlast },

	{ UpgradeId::ChainLightning, L"Arc Chain", L"Unlock Chain",     4,  5, Currency::Ore,      45, 1.80f, 285.f, 186.f,
	  true, StatId::ChainCount, 1.f, 0.f, true, StatId::ChainRange, 12.f, 0.f, true, FeatureId::ChainLightning },

	{ UpgradeId::ResonanceAmp,   L"Resonance", L"Boost Burst",      5,  1, Currency::Crystal,   6, 2.00f, 225.f, 244.f,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::ResonanceBurst },

	{ UpgradeId::LaserBeam,      L"Core Beam", L"Pierce Laser",     5,  1, Currency::Crystal,  10, 2.00f, 305.f, 244.f,
	  true, StatId::Range, 35.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::LaserBeam },

	{ UpgradeId::SynAreaChain,   L"Arc Nova",  L"Chain->AoE",       5,  1, Currency::Crystal,  12, 2.00f, 385.f, 244.f,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_AreaChain },

	// Right branch: Drones / Crit / Economy
	{ UpgradeId::DroneBay,       L"Drone Bay", L"+1 Drone",         0,  6, Currency::Ore,      35, 1.85f, 445.f, 128.f,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::DroneOverclock, L"Drone AI",  L"+Drone DMG/SPD",   9,  5, Currency::Ore,      40, 1.70f, 445.f, 186.f,
	  true, StatId::DroneDamageRatio, 0.15f, 0.f, true, StatId::DroneSpeed, 25.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SynChainDrone,  L"Arc Drone", L"Drone->Chain",    10,  1, Currency::Crystal,   8, 2.00f, 465.f, 244.f,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_ChainDrone },

	{ UpgradeId::CritModule,     L"Crit Lens", L"+8% Crit",         0,  5, Currency::Ore,      28, 1.70f, 540.f, 128.f,
	  true, StatId::CritChance, 0.08f, 0.f, true, StatId::CritMultiplier, 0.25f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OreRefinery,    L"Refinery",  L"+25% Yield",      12,  5, Currency::Ore,      45, 1.80f, 540.f, 186.f,
	  true, StatId::RewardMultiplier, 0.f, 0.25f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },
}};

constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[static_cast<size_t>(id)];
}

constexpr const UpgradeDef& GetUpgradeDefByIndex(size_t index)
{
	return UPGRADE_TABLE[index];
}
