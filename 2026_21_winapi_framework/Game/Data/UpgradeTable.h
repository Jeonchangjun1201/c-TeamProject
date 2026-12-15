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
	HeavyBit,
	BoreTempo,
	Afterburner,
	WideCut,
	TankReserve,
	ImpactLens,
	LongHaul,
	LeanBurn,
	PressureHull,
	Siphon,
	SwarmLink,
	HaulDrone,
	CrystalSieve,
	Escort,
	BayExpansion,
	Capacitor,
	BeamFocus,
	StormCell,
	PulseCoil,
	RiftMiner,
	ArcRange,
	Overload,
	IonLens,
	NovaWell,
	OrbitGuardian,
	OrbitWiden,
	FlameVial,
	FlameWiden,
	BoomerangSkill,
	BoomerangWiden,
	OreRocket,
	RocketWiden,
	MineLayer,
	MineWiden,
	Count
};

enum class SkillBranch : uint8_t
{
	Drill = 0,
	Energy,
	Drone,
	Survey,
	Core
};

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
	Guardian,
	Flame,
	Boomerang,
	Rocket,
	Mine,
	Count
};

constexpr size_t UPGRADE_COUNT = static_cast<size_t>(UpgradeId::Count);
constexpr int kNoSkillLink = -1;

constexpr int SkillLink(UpgradeId id)
{
	return static_cast<int>(id);
}

// Angle 0 points right. Positive angles run clockwise because screen Y grows downward.
constexpr float SKILL_TREE_ANCHOR_X = 340.f;
constexpr float SKILL_TREE_ANCHOR_Y = 184.f;
constexpr float SKILL_ORBIT_INNER = 52.f;
constexpr float SKILL_ORBIT_MANTLE = 90.f;
constexpr float SKILL_ORBIT_CRUST = 124.f;
constexpr float SKILL_ORBIT_RIM = 142.f;

struct SkillBranchDef
{
	SkillBranch id = SkillBranch::Drill;
	const wchar_t* panelTitle = L"";
	const wchar_t* sectorTitle = nullptr;
	float sectorAngleDeg = 0.f;
	bool hasDivider = false;
	float dividerAngleDeg = 0.f;
};

constexpr std::array<SkillBranchDef, 5> SKILL_BRANCHES = {{
	{ SkillBranch::Drill,  L"DRILL RIG SKILLS",       L"DRILL RIG", 180.f, true, -160.f },
	{ SkillBranch::Energy, L"ENERGY & CHAIN SKILLS",  L"ENERGY",    -90.f, true,  -40.f },
	{ SkillBranch::Drone,  L"DRONE & YIELD SKILLS",   L"DRONE",       8.f, true,   42.f },
	{ SkillBranch::Survey, L"SURVEY & FUEL SKILLS",   L"SURVEY",     96.f, true,  140.f },
	{ SkillBranch::Core,   L"CENTRAL CORE PROTOCOL",  nullptr,        0.f, false,   0.f },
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
	std::array<int, 3> parents = { kNoSkillLink, kNoSkillLink, kNoSkillLink };
	int maxLevel = 5;
	Currency currency = Currency::Ore;
	int64_t baseCost = 10;
	float growthRate = 1.6f;
	float orbitRadius = 0.f;
	float angleDeg = 0.f;
	float nodeRadius = 10.f;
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

// Outer crust roots have no parents. Paths step inward. Any inner shell opens the Core.
constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{
	{ UpgradeId::DrillPower, SkillBranch::Drill, L"Drill Head", L"+5 Damage and +8% damage per level",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 8, Currency::Ore, 12, 1.55f,
	  124.f, 169.f, 10.f, false, SkillIcon::DrillHead,
	  true, StatId::Damage, 5.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FireRate, SkillBranch::Drill, L"Overdrive", L"+0.7 mining rate per level",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 16, 1.6f,
	  124.f, 183.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.7f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::MoveSpeed, SkillBranch::Drill, L"Thrusters", L"+22 move speed per level",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 18, 1.6f,
	  124.f, 197.f, 10.f, false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 22.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FuelTank, SkillBranch::Drill, L"Fuel Cell", L"+4s dive fuel per level",
	  { SkillLink(UpgradeId::FireRate), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 20, 1.62f,
	  52.f, 186.2f, 10.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 4.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::AreaBlast, SkillBranch::Energy, L"Shockwave", L"Unlock splash. +8 radius and +8% splash",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 24, 1.7f,
	  124.f, -88.f, 10.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 8.f, 0.f, true, StatId::AreaDamageRatio, 0.08f, 0.f, true, FeatureId::AreaBlast },

	{ UpgradeId::ChainLightning, SkillBranch::Energy, L"Arc Chain", L"Kills arc to nearby ore. +1 chain",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 36, 1.75f,
	  124.f, -102.f, 10.f, false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, true, StatId::ChainRange, 10.f, 0.f, true, FeatureId::ChainLightning },

	{ UpgradeId::ResonanceAmp, SkillBranch::Energy, L"Resonance", L"Resonance ore detonates in a burst",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 4, 2.f,
	  124.f, -116.f, 10.f, false, SkillIcon::Diamond,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::ResonanceBurst },

	{ UpgradeId::LaserBeam, SkillBranch::Energy, L"Core Beam", L"Unlock a piercing beam. +24 range",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 6, 2.f,
	  90.f, -94.2f, 10.f, false, SkillIcon::Laser,
	  true, StatId::Range, 24.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::LaserBeam },

	{ UpgradeId::SynAreaChain, SkillBranch::Energy, L"Arc Nova", L"Chain hits also splash",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 8, 2.f,
	  124.f, -60.f, 10.f, false, SkillIcon::Nova,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_AreaChain },

	{ UpgradeId::DroneBay, SkillBranch::Drone, L"Drone Bay", L"+1 mining drone per level",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.8f,
	  124.f, 8.f, 10.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::DroneOverclock, SkillBranch::Drone, L"Drone AI", L"+12% drone damage and +20 speed",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 32, 1.7f,
	  90.f, -2.1f, 10.f, false, SkillIcon::DroneAi,
	  true, StatId::DroneDamageRatio, 0.12f, 0.f, true, StatId::DroneSpeed, 20.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SynChainDrone, SkillBranch::Drone, L"Arc Drone", L"Drone kills trigger Arc Chain",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 6, 2.f,
	  90.f, 15.8f, 10.f, false, SkillIcon::ArcDrone,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_ChainDrone },

	{ UpgradeId::CritModule, SkillBranch::Drone, L"Crit Lens", L"+6% crit chance and +20% crit damage",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 26, 1.68f,
	  124.f, 22.f, 10.f, false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.06f, 0.f, true, StatId::CritMultiplier, 0.2f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OreRefinery, SkillBranch::Drone, L"Refinery", L"+18% yield from every mineral",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 40, 1.75f,
	  52.f, 11.2f, 10.f, false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.18f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CoreSingularity, SkillBranch::Core, L"CORE BREAKER", L"+6 damage, +15% damage, +20% yield",
	  { SkillLink(UpgradeId::FuelTank), SkillLink(UpgradeId::LaserBeam), SkillLink(UpgradeId::SynChainDrone) },
	  5, Currency::Crystal, 5, 1.85f,
	  0.f, 0.f, 17.f, true, SkillIcon::Core,
	  true, StatId::Damage, 6.f, 0.15f, true, StatId::RewardMultiplier, 0.f, 0.20f, false, FeatureId::AreaBlast },

	{ UpgradeId::HeavyBit, SkillBranch::Drill, L"Heavy Bit", L"+7 damage per level. For deep crust",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 22, 1.6f,
	  124.f, 155.f, 10.f, false, SkillIcon::DrillHead,
	  true, StatId::Damage, 7.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BoreTempo, SkillBranch::Drill, L"Bore Tempo", L"+0.5 mining rate per level",
	  { SkillLink(UpgradeId::HeavyBit), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 24, 1.62f,
	  90.f, 155.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.5f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Afterburner, SkillBranch::Drill, L"Afterburner", L"+16 speed and +6% fuel efficiency",
	  { SkillLink(UpgradeId::MoveSpeed), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 26, 1.64f,
	  90.f, 190.8f, 10.f, false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 16.f, 0.f, true, StatId::FuelEfficiency, 0.f, 0.06f, false, FeatureId::AreaBlast },

	{ UpgradeId::WideCut, SkillBranch::Drill, L"Wide Cut", L"+6 blast radius and +3 damage",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 30, 1.66f,
	  90.f, 172.9f, 10.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 6.f, 0.f, true, StatId::Damage, 3.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::TankReserve, SkillBranch::Drill, L"Reserve Tank", L"+5s fuel per level",
	  { SkillLink(UpgradeId::MoveSpeed), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.66f,
	  90.f, 208.7f, 10.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 5.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::ImpactLens, SkillBranch::Drill, L"Impact Lens", L"+5% crit chance per level",
	  { SkillLink(UpgradeId::BoreTempo), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 4, 1.8f,
	  52.f, 155.f, 10.f, false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.05f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::LongHaul, SkillBranch::Survey, L"Long Haul", L"+6s fuel. The ticket past the crust",
	  { SkillLink(UpgradeId::FuelTank), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 34, 1.7f,
	  52.f, 122.5f, 10.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 6.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::LeanBurn, SkillBranch::Survey, L"Lean Burn", L"+8% fuel efficiency per level",
	  { SkillLink(UpgradeId::LongHaul), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 36, 1.7f,
	  52.f, 91.2f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FuelEfficiency, 0.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::PressureHull, SkillBranch::Survey, L"Pressure Hull", L"+8% less depth fuel drain",
	  { SkillLink(UpgradeId::LongHaul), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 5, 1.8f,
	  52.f, 60.f, 10.f, false, SkillIcon::Hex,
	  true, StatId::PressureShield, 0.08f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Siphon, SkillBranch::Survey, L"Siphon", L"Breaking ore refunds fuel. Rare ore refunds more",
	  { SkillLink(UpgradeId::LeanBurn), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 6, 1.85f,
	  78.f, 78.f, 10.f, false, SkillIcon::Diamond,
	  true, StatId::FuelRefill, 0.12f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SwarmLink, SkillBranch::Drone, L"Swarm Link", L"+1 drone per level",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 48, 1.85f,
	  124.f, -20.f, 10.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::HaulDrone, SkillBranch::Drone, L"Hauler", L"+12% yield per level",
	  { SkillLink(UpgradeId::SwarmLink), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 42, 1.72f,
	  90.f, -20.f, 10.f, false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.12f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CrystalSieve, SkillBranch::Drone, L"Crystal Sieve", L"+15% crystal from crystal ore",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 5, 1.8f,
	  90.f, 33.7f, 10.f, false, SkillIcon::Diamond,
	  true, StatId::CrystalYield, 0.15f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Escort, SkillBranch::Drone, L"Escort", L"+28 drone speed per level",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 30, 1.65f,
	  52.f, -20.f, 10.f, false, SkillIcon::DroneAi,
	  true, StatId::DroneSpeed, 28.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BayExpansion, SkillBranch::Drone, L"Bay Expansion", L"+1 drone per level",
	  { SkillLink(UpgradeId::SwarmLink), kNoSkillLink, kNoSkillLink }, 3, Currency::Crystal, 8, 1.9f,
	  124.f, -6.f, 10.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Capacitor, SkillBranch::Energy, L"Capacitor", L"+1 chain target per level",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 38, 1.75f,
	  90.f, -112.1f, 10.f, false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BeamFocus, SkillBranch::Energy, L"Beam Focus", L"+18 mining range per level",
	  { SkillLink(UpgradeId::LaserBeam), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 5, 1.8f,
	  90.f, -76.3f, 10.f, false, SkillIcon::Laser,
	  true, StatId::Range, 18.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::StormCell, SkillBranch::Energy, L"Storm Cell", L"+10 blast radius per level",
	  { SkillLink(UpgradeId::ResonanceAmp), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 34, 1.7f,
	  124.f, -130.f, 10.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 10.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::PulseCoil, SkillBranch::Energy, L"Pulse Coil", L"+0.6 mining rate per level",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.64f,
	  124.f, -74.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.6f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::RiftMiner, SkillBranch::Energy, L"Rift Miner", L"+8% damage per level against deep ore",
	  { SkillLink(UpgradeId::SynAreaChain), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 6, 1.8f,
	  90.f, -58.4f, 10.f, false, SkillIcon::Nova,
	  true, StatId::Damage, 0.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::ArcRange, SkillBranch::Energy, L"Arc Reach", L"+16 chain range per level",
	  { SkillLink(UpgradeId::Capacitor), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 32, 1.68f,
	  90.f, -130.f, 10.f, false, SkillIcon::Bolt,
	  true, StatId::ChainRange, 16.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Overload, SkillBranch::Energy, L"Overload", L"+0.45 mining rate per level",
	  { SkillLink(UpgradeId::ArcRange), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 5, 1.8f,
	  52.f, -130.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.45f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::IonLens, SkillBranch::Energy, L"Ion Lens", L"+12 range and +4 damage",
	  { SkillLink(UpgradeId::LaserBeam), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 7, 1.85f,
	  52.f, -98.8f, 10.f, false, SkillIcon::Laser,
	  true, StatId::Range, 12.f, 0.f, true, StatId::Damage, 4.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::NovaWell, SkillBranch::Energy, L"Nova Well", L"+10% splash damage per level",
	  { SkillLink(UpgradeId::SynAreaChain), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 6, 1.8f,
	  52.f, -67.5f, 10.f, false, SkillIcon::Nova,
	  true, StatId::AreaDamageRatio, 0.10f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	// Survivors-style mining weapons (TangTang-inspired)
	{ UpgradeId::OrbitGuardian, SkillBranch::Energy, L"궤도 수호", L"주위를 도는 칼날이 광물을 채굴한다",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, Currency::Ore, 40, 2.f,
	  124.f, -48.f, 10.f, false, SkillIcon::Guardian,
	  true, StatId::OrbitCount, 3.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::OrbitGuardian },

	{ UpgradeId::OrbitWiden, SkillBranch::Energy, L"궤도 확장", L"칼날 +1, 궤도 반경 +8",
	  { SkillLink(UpgradeId::OrbitGuardian), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 28, 1.7f,
	  90.f, -48.f, 10.f, false, SkillIcon::Guardian,
	  true, StatId::OrbitCount, 1.f, 0.f, true, StatId::OrbitRadius, 8.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FlameVial, SkillBranch::Energy, L"화염 장판", L"발밑 원형 장판이 주기적으로 광물을 태운다",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, Currency::Ore, 38, 2.f,
	  124.f, -32.f, 10.f, false, SkillIcon::Flame,
	  true, StatId::FieldRadius, 10.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::FlameField },

	{ UpgradeId::FlameWiden, SkillBranch::Energy, L"화염 확산", L"장판 반경 +12",
	  { SkillLink(UpgradeId::FlameVial), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 26, 1.7f,
	  90.f, -32.f, 10.f, false, SkillIcon::Flame,
	  true, StatId::FieldRadius, 12.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BoomerangSkill, SkillBranch::Energy, L"부메랑", L"전방으로 던져 돌아오며 경로상 광물을 친다",
	  { SkillLink(UpgradeId::PulseCoil), kNoSkillLink, kNoSkillLink }, 1, Currency::Ore, 36, 2.f,
	  124.f, -18.f, 10.f, false, SkillIcon::Boomerang,
	  true, StatId::ProjectileCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Boomerang },

	{ UpgradeId::BoomerangWiden, SkillBranch::Energy, L"다중 부메랑", L"부메랑 개수 +1",
	  { SkillLink(UpgradeId::BoomerangSkill), kNoSkillLink, kNoSkillLink }, 3, Currency::Ore, 30, 1.75f,
	  90.f, -18.f, 10.f, false, SkillIcon::Boomerang,
	  true, StatId::ProjectileCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OreRocket, SkillBranch::Energy, L"광석 로켓", L"가까운 광물로 유도 후 착탄 스플래시",
	  { SkillLink(UpgradeId::StormCell), kNoSkillLink, kNoSkillLink }, 1, Currency::Ore, 42, 2.f,
	  124.f, -145.f, 10.f, false, SkillIcon::Rocket,
	  true, StatId::AreaDamageRatio, 0.08f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::OreRocket },

	{ UpgradeId::RocketWiden, SkillBranch::Energy, L"로켓 연사", L"착탄 반경 +8, 스플래시 +8%",
	  { SkillLink(UpgradeId::OreRocket), kNoSkillLink, kNoSkillLink }, 3, Currency::Ore, 32, 1.75f,
	  90.f, -145.f, 10.f, false, SkillIcon::Rocket,
	  true, StatId::AreaRadius, 8.f, 0.f, true, StatId::AreaDamageRatio, 0.08f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::MineLayer, SkillBranch::Energy, L"채굴 지뢰", L"발밑에 지뢰를 설치해 폭발 채굴한다",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, Currency::Ore, 34, 2.f,
	  124.f, -160.f, 10.f, false, SkillIcon::Mine,
	  true, StatId::FieldRadius, 8.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::MineField },

	{ UpgradeId::MineWiden, SkillBranch::Energy, L"지뢰 팩", L"지뢰 폭발 반경 +10",
	  { SkillLink(UpgradeId::MineLayer), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 24, 1.7f,
	  90.f, -160.f, 10.f, false, SkillIcon::Mine,
	  true, StatId::FieldRadius, 10.f, 0.f, true, StatId::AreaRadius, 6.f, 0.f, false, FeatureId::AreaBlast },
}};

constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[static_cast<size_t>(id)];
}

constexpr const UpgradeDef& GetUpgradeDefByIndex(size_t index)
{
	return UPGRADE_TABLE[index];
}
