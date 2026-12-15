#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "Game/Common/GameTypes.h"

<<<<<<< Updated upstream
// Append new ids BEFORE Count. Save slots are the enum ordinal, so never insert or reorder.
=======
>>>>>>> Stashed changes
enum class UpgradeId : uint8_t
{
	DrillPower = 0,
	FireRate,
	MoveSpeed,
<<<<<<< Updated upstream
	FuelTank,
	AreaBlast,
	ChainLightning,
	ResonanceAmp,
	LaserBeam,
	SynAreaChain,
	DroneBay,
	DroneOverclock,
	SynChainDrone,
=======
	HeavyBit,
	BoreTempo,
	ImpactLens,
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
	Escort,
	BayExpansion,
	Capacitor,
=======
	LaserBeam,
>>>>>>> Stashed changes
	BeamFocus,
	StormCell,
	PulseCoil,
	RiftMiner,
	ArcRange,
	Overload,
	IonLens,
<<<<<<< Updated upstream
	NovaWell,
=======
	OrbitBlades,
	OrbitWiden,
	SerpentDrill,
	SerpentGrow,
	Shockwave,
>>>>>>> Stashed changes
	Count
};

enum class SkillBranch : uint8_t
{
	Drill = 0,
<<<<<<< Updated upstream
	Energy,
	Drone,
	Survey,
	Core
=======
	Crit,
	Beam,
	Orbit,
	Count
>>>>>>> Stashed changes
};

enum class SkillIcon : uint8_t
{
	DrillHead = 0,
	Chevrons,
	Thruster,
<<<<<<< Updated upstream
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
=======
	Heavy,
	Tempo,
	Lens,
	Crit,
	Refinery,
	Sieve,
	Laser,
	Focus,
	Ion,
	Orbit,
	OrbitWide,
	Serpent,
	SerpentGrow,
	Shockwave,
>>>>>>> Stashed changes
	Count
};

constexpr size_t UPGRADE_COUNT = static_cast<size_t>(UpgradeId::Count);
<<<<<<< Updated upstream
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
=======
constexpr size_t ToIndex(UpgradeId id) { return static_cast<size_t>(id); }

#pragma region Depth
constexpr float SKILL_TREE_ANCHOR_X = 360.f;
constexpr float SKILL_TREE_ANCHOR_Y = 168.f;
constexpr float SKILL_ORBIT_INNER = 48.f;
constexpr float SKILL_ORBIT_MANTLE = 84.f;
constexpr float SKILL_ORBIT_CRUST = 116.f;
constexpr float SKILL_ORBIT_RIM = 132.f;
constexpr float SKILL_NODE_RADIUS = 12.f;

constexpr float HANGAR_DOCK_Y = 338.f;
constexpr float HANGAR_DOCK_H = 44.f;
#pragma endregion

struct SkillBranchDef
{
	SkillBranch id = SkillBranch::Drill;
	const wchar_t* sectorTitle = L"";
	float sectorAngleDeg = 0.f;
	float dividerAngleDeg = 0.f;
	bool hasDivider = true;
};

constexpr std::array<SkillBranchDef, 4> SKILL_BRANCHES = {{
	{ SkillBranch::Drill, L"드릴", 170.f, 130.f, true },
	{ SkillBranch::Crit,  L"치명", 25.f,  350.f, true },
	{ SkillBranch::Beam,  L"빔",  -90.f, -50.f, true },
	{ SkillBranch::Orbit, L"궤도", 280.f, 230.f, true },
}};

struct StatBonus
{
	StatId stat = StatId::Count;
	float flat = 0.f;
	float percent = 0.f;
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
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
=======
	const wchar_t* name = L"";
	const wchar_t* desc = L"";
	UpgradeId parent = UpgradeId::Count;
	SkillBranch branch = SkillBranch::Drill;
	SkillIcon icon = SkillIcon::DrillHead;

	int maxLevel = 5;
	int64_t baseCost = 10;
	float growthRate = 1.6f;

	float orbitRadius = 0.f;
	float angleDeg = 0.f;

	StatBonus bonus1{};
	StatBonus bonus2{};
	FeatureId feature = FeatureId::Count;
	int requiredCores = 0;
>>>>>>> Stashed changes
};

// Outer crust roots have no parents. Paths step inward. Any inner shell opens the Core.
constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{
<<<<<<< Updated upstream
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
}};

=======
	{ .id = UpgradeId::DrillPower, .name = L"드릴 헤드", .desc = L"기본 채굴 피해를 올립니다.",
	  .branch = SkillBranch::Drill, .icon = SkillIcon::DrillHead,
	  .maxLevel = 8, .baseCost = 12, .growthRate = 1.55f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 170.f,
	  .bonus1 = { StatId::Damage, 5.f, 0.08f } },

	{ .id = UpgradeId::FireRate, .name = L"채굴 속도", .desc = L"초당 채굴 횟수를 늘립니다.",
	  .parent = UpgradeId::DrillPower, .branch = SkillBranch::Drill, .icon = SkillIcon::Chevrons,
	  .maxLevel = 6, .baseCost = 16, .growthRate = 1.6f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 190.f,
	  .bonus1 = { StatId::FireRate, 0.7f } },

	{ .id = UpgradeId::MoveSpeed, .name = L"추진기", .desc = L"이동 속도를 올립니다.",
	  .parent = UpgradeId::DrillPower, .branch = SkillBranch::Drill, .icon = SkillIcon::Thruster,
	  .maxLevel = 5, .baseCost = 18, .growthRate = 1.6f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 150.f,
	  .bonus1 = { StatId::MoveSpeed, 22.f } },

	{ .id = UpgradeId::HeavyBit, .name = L"중드릴", .desc = L"한 타 피해를 크게 올립니다.",
	  .parent = UpgradeId::DrillPower, .branch = SkillBranch::Drill, .icon = SkillIcon::Heavy,
	  .maxLevel = 6, .baseCost = 22, .growthRate = 1.6f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 210.f,
	  .bonus1 = { StatId::Damage, 7.f } },

	{ .id = UpgradeId::BoreTempo, .name = L"천공 템포", .desc = L"채굴 리듬을 빠르게 만듭니다.",
	  .parent = UpgradeId::HeavyBit, .branch = SkillBranch::Drill, .icon = SkillIcon::Tempo,
	  .maxLevel = 5, .baseCost = 24, .growthRate = 1.62f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 210.f,
	  .bonus1 = { StatId::FireRate, 0.5f } },

	{ .id = UpgradeId::ImpactLens, .name = L"충격 렌즈", .desc = L"치명타 확률을 올립니다.",
	  .parent = UpgradeId::BoreTempo, .branch = SkillBranch::Drill, .icon = SkillIcon::Lens,
	  .maxLevel = 5, .baseCost = 4, .growthRate = 1.8f,
	  .orbitRadius = SKILL_ORBIT_INNER, .angleDeg = 210.f,
	  .bonus1 = { StatId::CritChance, 0.05f } },

	{ .id = UpgradeId::CritModule, .name = L"치명 렌즈", .desc = L"치명타 확률과 배율을 올립니다. 광맥 입장 조건.",
	  .parent = UpgradeId::DrillPower, .branch = SkillBranch::Crit, .icon = SkillIcon::Crit,
	  .maxLevel = 5, .baseCost = 26, .growthRate = 1.68f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 20.f,
	  .bonus1 = { StatId::CritChance, 0.06f },
	  .bonus2 = { StatId::CritMultiplier, 0.2f } },

	{ .id = UpgradeId::OreRefinery, .name = L"정제소", .desc = L"채굴 보상 배율을 올립니다.",
	  .parent = UpgradeId::CritModule, .branch = SkillBranch::Crit, .icon = SkillIcon::Refinery,
	  .maxLevel = 5, .baseCost = 40, .growthRate = 1.75f,
	  .orbitRadius = SKILL_ORBIT_INNER, .angleDeg = 8.f,
	  .bonus1 = { StatId::RewardMultiplier, 0.f, 0.18f } },

	{ .id = UpgradeId::CrystalSieve, .name = L"수정 체", .desc = L"수정 관련 추가 수익을 올립니다.",
	  .parent = UpgradeId::CritModule, .branch = SkillBranch::Crit, .icon = SkillIcon::Sieve,
	  .maxLevel = 5, .baseCost = 5, .growthRate = 1.8f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 35.f,
	  .bonus1 = { StatId::CrystalYield, 0.15f } },

	{ .id = UpgradeId::LaserBeam, .name = L"코어 빔", .desc = L"레이저 채굴을 해금합니다. 균열 입장 조건.",
	  .parent = UpgradeId::FireRate, .branch = SkillBranch::Beam, .icon = SkillIcon::Laser,
	  .maxLevel = 1, .baseCost = 6, .growthRate = 2.f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = -95.f,
	  .bonus1 = { StatId::Range, 10.f },
	  .feature = FeatureId::LaserBeam },

	{ .id = UpgradeId::BeamFocus, .name = L"빔 집속", .desc = L"연쇄 채굴을 해금합니다. 심연 입장 조건.",
	  .parent = UpgradeId::LaserBeam, .branch = SkillBranch::Beam, .icon = SkillIcon::Focus,
	  .maxLevel = 4, .baseCost = 5, .growthRate = 1.8f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = -75.f,
	  .bonus1 = { StatId::Range, 8.f },
	  .feature = FeatureId::ChainLightning },

	{ .id = UpgradeId::IonLens, .name = L"이온 렌즈", .desc = L"사거리와 드론을 늘립니다.",
	  .parent = UpgradeId::LaserBeam, .branch = SkillBranch::Beam, .icon = SkillIcon::Ion,
	  .maxLevel = 4, .baseCost = 7, .growthRate = 1.85f,
	  .orbitRadius = SKILL_ORBIT_INNER, .angleDeg = -100.f,
	  .bonus1 = { StatId::Range, 6.f },
	  .bonus2 = { StatId::DroneCount, 1.f } },

	{ .id = UpgradeId::OrbitBlades, .name = L"궤도 칼날", .desc = L"주위를 도는 칼날이 광물을 자동 타격합니다.",
	  .parent = UpgradeId::DrillPower, .branch = SkillBranch::Orbit, .icon = SkillIcon::Orbit,
	  .maxLevel = 1, .baseCost = 35, .growthRate = 2.f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 290.f,
	  .bonus1 = { StatId::OrbitBladeCount, 3.f },
	  .feature = FeatureId::OrbitBlades,
	  .requiredCores = 0 },

	{ .id = UpgradeId::OrbitWiden, .name = L"궤도 확장", .desc = L"칼날 수와 궤도 반경을 늘립니다.",
	  .parent = UpgradeId::OrbitBlades, .branch = SkillBranch::Orbit, .icon = SkillIcon::OrbitWide,
	  .maxLevel = 4, .baseCost = 28, .growthRate = 1.7f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 290.f,
	  .bonus1 = { StatId::OrbitRadius, 8.f },
	  .bonus2 = { StatId::OrbitBladeCount, 1.f },
	  .requiredCores = 0 },

	{ .id = UpgradeId::SerpentDrill, .name = L"뱀 드릴", .desc = L"몸을 따라오는 뱀이 스치며 채굴합니다.",
	  .parent = UpgradeId::MoveSpeed, .branch = SkillBranch::Orbit, .icon = SkillIcon::Serpent,
	  .maxLevel = 1, .baseCost = 45, .growthRate = 2.f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 255.f,
	  .bonus1 = { StatId::SerpentLength, 5.f },
	  .feature = FeatureId::SerpentDrill,
	  .requiredCores = 1 },

	{ .id = UpgradeId::SerpentGrow, .name = L"뱀 성장", .desc = L"뱀 마디 길이를 늘립니다.",
	  .parent = UpgradeId::SerpentDrill, .branch = SkillBranch::Orbit, .icon = SkillIcon::SerpentGrow,
	  .maxLevel = 4, .baseCost = 32, .growthRate = 1.72f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 255.f,
	  .bonus1 = { StatId::SerpentLength, 2.f },
	  .requiredCores = 1 },

	{ .id = UpgradeId::Shockwave, .name = L"충격파", .desc = L"광물 파괴 시 주변에 장판형 피해를 줍니다.",
	  .parent = UpgradeId::HeavyBit, .branch = SkillBranch::Drill, .icon = SkillIcon::Shockwave,
	  .maxLevel = 1, .baseCost = 40, .growthRate = 2.f,
	  .orbitRadius = SKILL_ORBIT_MANTLE, .angleDeg = 225.f,
	  .bonus1 = { StatId::AreaRadius, 12.f },
	  .bonus2 = { StatId::AreaDamageRatio, 0.15f },
	  .feature = FeatureId::AreaBlast,
	  .requiredCores = 0 },
}};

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

>>>>>>> Stashed changes
constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[static_cast<size_t>(id)];
}

constexpr const UpgradeDef& GetUpgradeDefByIndex(size_t index)
{
<<<<<<< Updated upstream
	return UPGRADE_TABLE[index];
=======
	return def.parent != UpgradeId::Count;
}

constexpr const wchar_t* GetBranchName(SkillBranch b)
{
	switch (b)
	{
	case SkillBranch::Drill: return L"드릴";
	case SkillBranch::Crit:  return L"치명";
	case SkillBranch::Beam:  return L"빔";
	case SkillBranch::Orbit: return L"궤도";
	default: return L"";
	}
>>>>>>> Stashed changes
}
