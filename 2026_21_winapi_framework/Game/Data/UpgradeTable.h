#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "Game/Common/GameTypes.h"

// Append new ids BEFORE Count. Save slots are the enum ordinal, so never insert or reorder.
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
	CoreSingularity,
	Count
};

enum class SkillBranch : uint8_t
{
	Drill = 0,
	Energy,
	Drone,
	Core
};

// Glyph id. Several upgrades may share one icon.
// A brand new shape is drawn in SkillIconDrawer; the node view does not switch on UpgradeId.
enum class SkillIcon : uint8_t
{
	DrillHead = 0,
	Chevrons,
	Thruster,
	FuelCell,
	Shockwave,
	Bolt,
	Diamond,
	Laser,
	Nova,
	DroneFrame,
	DroneAi,
	ArcDrone,
	Crosshair,
	Hex,
	Core,
	Count
};

constexpr size_t UPGRADE_COUNT = static_cast<size_t>(UpgradeId::Count);
constexpr int kNoSkillLink = -1;

// Parent slots store UpgradeId ordinals. -1 means "no parent".
constexpr int SkillLink(UpgradeId id)
{
	return static_cast<int>(id);
}

// Shared constellation space (logical 640x360).
// Angle 0 points right, and positive angles run clockwise because screen Y grows downward.
constexpr float SKILL_TREE_ANCHOR_X = 340.f;
constexpr float SKILL_TREE_ANCHOR_Y = 184.f;
constexpr float SKILL_ORBIT_INNER = 48.f;
constexpr float SKILL_ORBIT_MANTLE = 92.f;
constexpr float SKILL_ORBIT_CRUST = 136.f;
constexpr float SKILL_ORBIT_RIM = 156.f;

struct SkillBranchDef
{
	SkillBranch id = SkillBranch::Drill;
	const wchar_t* panelTitle = L"";
	const wchar_t* sectorTitle = nullptr;
	float sectorAngleDeg = 0.f;
	bool hasDivider = false;
	float dividerAngleDeg = 0.f;
};

// A new branch is one row: panel title, rim label, and the divider ray on its edge.
constexpr std::array<SkillBranchDef, 4> SKILL_BRANCHES = {{
	{ SkillBranch::Drill,  L"DRILL RIG SKILLS",       L"DRILL RIG",     180.f, true, -145.f },
	{ SkillBranch::Energy, L"ENERGY & CHAIN SKILLS",  L"ENERGY",        -90.f, true,  -35.f },
	{ SkillBranch::Drone,  L"DRONE & YIELD SKILLS",   L"DRONE & YIELD",   0.f, true,   90.f },
	{ SkillBranch::Core,   L"CENTRAL CORE PROTOCOL",  nullptr,            0.f, false,   0.f },
}};

constexpr const SkillBranchDef& GetBranchDef(SkillBranch branch)
{
	for (const SkillBranchDef& def : SKILL_BRANCHES)
	{
		if (def.id == branch)
			return def;
	}
	return SKILL_BRANCHES[0];
}

constexpr const wchar_t* GetBranchName(SkillBranch branch)
{
	return GetBranchDef(branch).panelTitle;
}

struct UpgradeDef
{
	UpgradeId id = UpgradeId::DrillPower;
	SkillBranch branch = SkillBranch::Drill;
	const wchar_t* name = L"";
	const wchar_t* desc = L"";
	// Up to 3 parents. All kNoSkillLink = outer-crust root.
	// Otherwise unlocked when ANY parent reaches level >= 1 (paths converge on the Core).
	std::array<int, 3> parents = { kNoSkillLink, kNoSkillLink, kNoSkillLink };
	int maxLevel = 5;
	Currency currency = Currency::Ore;
	int64_t baseCost = 10;
	float growthRate = 1.6f;

	// Polar slot around SKILL_TREE_ANCHOR. Radius 0 is the Core.
	// Use SKILL_ORBIT_* or any radius; the view, links, and tooltip read this and do not hardcode slots.
	float orbitRadius = 0.f;
	float angleDeg = 0.f;
	float nodeRadius = 14.f;
	bool hub = false;
	SkillIcon icon = SkillIcon::DrillHead;

	bool hasStat = false;
	StatId stat = StatId::Damage;
	float flatPerLevel = 0.f;
	float addPctPerLevel = 0.f;

	bool hasStat2 = false;
	StatId stat2 = StatId::Damage;
	float flatPerLevel2 = 0.f;
	float addPctPerLevel2 = 0.f;

	bool unlocksFeature = false;
	FeatureId feature = FeatureId::AreaBlast;
};

// To add a skill: append an UpgradeId, then append one row here.
// Links, orbit, icon, and stats live on the row. No view switch on the id.
constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{
	{ UpgradeId::DrillPower, SkillBranch::Drill, L"Drill Head", L"+5 Base Damage & +8% DMG per level",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 10, Currency::Ore, 10, 1.55f,
	  SKILL_ORBIT_CRUST, 180.f, 14.f, false, SkillIcon::DrillHead,
	  true, StatId::Damage, 5.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FireRate, SkillBranch::Drill, L"Overdrive", L"+1.0/s Mining Rate per level",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 18, 1.65f,
	  SKILL_ORBIT_MANTLE, 180.f, 14.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 1.0f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::MoveSpeed, SkillBranch::Drill, L"Thrusters", L"+28 Move Speed & +10 Mining Range",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 22, 1.60f,
	  132.48f, 151.12f, 14.f, false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 28.f, 0.f, true, StatId::Range, 10.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FuelTank, SkillBranch::Drill, L"Fuel Cell", L"+6s Dive Fuel capacity per level",
	  { SkillLink(UpgradeId::FireRate), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 25, 1.65f,
	  SKILL_ORBIT_INNER, 180.f, 14.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 6.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::AreaBlast, SkillBranch::Energy, L"Shockwave", L"Unlock AoE splash on hit (+Radius/DMG)",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 25, 1.75f,
	  SKILL_ORBIT_CRUST, -90.f, 14.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 12.f, 0.f, true, StatId::AreaDamageRatio, 0.12f, 0.f, true, FeatureId::AreaBlast },

	{ UpgradeId::ChainLightning, SkillBranch::Energy, L"Arc Chain", L"Kills arc lightning to nearby minerals",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 40, 1.80f,
	  SKILL_ORBIT_MANTLE, -90.f, 14.f, false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, true, StatId::ChainRange, 12.f, 0.f, true, FeatureId::ChainLightning },

	{ UpgradeId::ResonanceAmp, SkillBranch::Energy, L"Resonance", L"Greatly amplifies Resonance mineral bursts",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 5, 2.00f,
	  124.40f, -126.49f, 14.f, false, SkillIcon::Diamond,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::ResonanceBurst },

	{ UpgradeId::LaserBeam, SkillBranch::Energy, L"Core Beam", L"Unlocks piercing mining laser (+35 Range)",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 8, 2.00f,
	  SKILL_ORBIT_INNER, -90.f, 14.f, false, SkillIcon::Laser,
	  true, StatId::Range, 35.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::LaserBeam },

	{ UpgradeId::SynAreaChain, SkillBranch::Energy, L"Arc Nova", L"Synergy: Chain hits trigger Shockwave AoE",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 10, 2.00f,
	  124.40f, -53.51f, 14.f, false, SkillIcon::Nova,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_AreaChain },

	{ UpgradeId::DroneBay, SkillBranch::Drone, L"Drone Bay", L"+1 Autonomous Mining Drone per level",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 30, 1.85f,
	  SKILL_ORBIT_CRUST, 0.f, 14.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::DroneOverclock, SkillBranch::Drone, L"Drone AI", L"+15% Drone DMG & +25 Drone Speed",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 38, 1.70f,
	  SKILL_ORBIT_MANTLE, 0.f, 14.f, false, SkillIcon::DroneAi,
	  true, StatId::DroneDamageRatio, 0.15f, 0.f, true, StatId::DroneSpeed, 25.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SynChainDrone, SkillBranch::Drone, L"Arc Drone", L"Synergy: Drone kills trigger Arc Chain",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 7, 2.00f,
	  SKILL_ORBIT_INNER, 0.f, 14.f, false, SkillIcon::ArcDrone,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_ChainDrone },

	{ UpgradeId::CritModule, SkillBranch::Drone, L"Crit Lens", L"+8% Crit Chance & +25% Crit Multiplier",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.70f,
	  132.48f, 28.88f, 14.f, false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.08f, 0.f, true, StatId::CritMultiplier, 0.25f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OreRefinery, SkillBranch::Drone, L"Refinery", L"+25% Resource Yield from all minerals",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 45, 1.80f,
	  97.65f, 55.01f, 14.f, false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.25f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CoreSingularity, SkillBranch::Core, L"CORE BREAKER", L"+20% All DMG & +30% Yield per level",
	  { SkillLink(UpgradeId::FuelTank), SkillLink(UpgradeId::LaserBeam), SkillLink(UpgradeId::SynChainDrone) },
	  5, Currency::Crystal, 6, 1.90f,
	  0.f, 0.f, 19.f, true, SkillIcon::Core,
	  true, StatId::Damage, 8.f, 0.20f, true, StatId::RewardMultiplier, 0.f, 0.30f, false, FeatureId::AreaBlast },
}};

constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[static_cast<size_t>(id)];
}

constexpr const UpgradeDef& GetUpgradeDefByIndex(size_t index)
{
	return UPGRADE_TABLE[index];
}
