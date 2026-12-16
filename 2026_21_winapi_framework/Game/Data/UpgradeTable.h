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
	OrbitBlades,
	RicochetDrill,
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
	Orbit,
	Ricochet,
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
	{ SkillBranch::Drill,  L"채굴 장비 강화",       L"채굴", 180.f, true, -160.f },
	{ SkillBranch::Energy, L"에너지와 연쇄 공격",  L"에너지",    -90.f, true,  -40.f },
	{ SkillBranch::Drone,  L"드론과 자원 수집",   L"드론",       8.f, true,   42.f },
	{ SkillBranch::Survey, L"탐사와 연료",   L"탐사",     96.f, true,  140.f },
	{ SkillBranch::Core,   L"중심 코어 강화",  nullptr,        0.f, false,   0.f },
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
	{ UpgradeId::DrillPower, SkillBranch::Drill, L"채굴 드릴", L"공격력 +5, 공격력 +8%",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 8, Currency::Ore, 12, 1.55f,
	  124.f, 169.f, 10.f, false, SkillIcon::DrillHead,
	  true, StatId::Damage, 5.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FireRate, SkillBranch::Drill, L"고속 채굴", L"초당 채굴 횟수 +0.7",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 16, 1.6f,
	  124.f, 183.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.7f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::MoveSpeed, SkillBranch::Drill, L"추진기", L"이동 속도 +22",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 18, 1.6f,
	  124.f, 197.f, 10.f, false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 22.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FuelTank, SkillBranch::Drill, L"연료 전지", L"최대 연료 +4초",
	  { SkillLink(UpgradeId::FireRate), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 20, 1.62f,
	  52.f, 186.2f, 10.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 4.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::AreaBlast, SkillBranch::Energy, L"충격파", L"범위 공격 해금. 반경 +8, 범위 피해 +8%",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 24, 1.7f,
	  124.f, -88.f, 10.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 8.f, 0.f, true, StatId::AreaDamageRatio, 0.08f, 0.f, true, FeatureId::AreaBlast },

	{ UpgradeId::ChainLightning, SkillBranch::Energy, L"연쇄 전격", L"자동 방전과 연쇄 공격 해금. 대상 +1, 사거리 +10",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 36, 1.75f,
	  124.f, -102.f, 10.f, false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, true, StatId::ChainRange, 10.f, 0.f, true, FeatureId::ChainLightning },

	{ UpgradeId::ResonanceAmp, SkillBranch::Energy, L"공명 증폭", L"공명석이 터질 때 폭발 범위와 피해가 증가합니다.",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 4, 2.f,
	  124.f, -116.f, 10.f, false, SkillIcon::Diamond,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::ResonanceBurst },

	{ UpgradeId::LaserBeam, SkillBranch::Energy, L"관통 광선", L"광물을 관통하는 광선 해금. 사거리 +24",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 6, 2.f,
	  90.f, -94.2f, 10.f, false, SkillIcon::Laser,
	  true, StatId::Range, 24.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::LaserBeam },

	{ UpgradeId::SynAreaChain, SkillBranch::Energy, L"전격 폭발", L"연쇄 전격이 주변 광물에도 피해를 줍니다.",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 8, 2.f,
	  124.f, -60.f, 10.f, false, SkillIcon::Nova,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_AreaChain },

	{ UpgradeId::DroneBay, SkillBranch::Drone, L"드론 격납고", L"자동 채굴 드론 +1대",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.8f,
	  124.f, 8.f, 10.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::DroneOverclock, SkillBranch::Drone, L"드론 제어", L"드론 공격력 +12%, 이동 속도 +20",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 32, 1.7f,
	  90.f, -2.1f, 10.f, false, SkillIcon::DroneAi,
	  true, StatId::DroneDamageRatio, 0.12f, 0.f, true, StatId::DroneSpeed, 20.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SynChainDrone, SkillBranch::Drone, L"전격 드론", L"드론이 광물을 파괴하면 연쇄 전격이 발동합니다.",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 1, Currency::Crystal, 6, 2.f,
	  90.f, 15.8f, 10.f, false, SkillIcon::ArcDrone,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_ChainDrone },

	{ UpgradeId::CritModule, SkillBranch::Drone, L"치명타 렌즈", L"치명타 확률 +6%, 치명타 피해 +20%",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 26, 1.68f,
	  124.f, 22.f, 10.f, false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.06f, 0.f, true, StatId::CritMultiplier, 0.2f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OreRefinery, SkillBranch::Drone, L"정제소", L"모든 광물의 획득량 +18%",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 40, 1.75f,
	  52.f, 11.2f, 10.f, false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.18f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CoreSingularity, SkillBranch::Core, L"코어 분쇄기", L"공격력 +6, 공격력 +15%, 자원 획득량 +20%",
	  { SkillLink(UpgradeId::FuelTank), SkillLink(UpgradeId::LaserBeam), SkillLink(UpgradeId::SynChainDrone) },
	  5, Currency::Crystal, 5, 1.85f,
	  0.f, 0.f, 17.f, true, SkillIcon::Core,
	  true, StatId::Damage, 6.f, 0.15f, true, StatId::RewardMultiplier, 0.f, 0.20f, false, FeatureId::AreaBlast },

	{ UpgradeId::HeavyBit, SkillBranch::Drill, L"중량 드릴", L"공격력 +7",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, Currency::Ore, 22, 1.6f,
	  124.f, 155.f, 10.f, false, SkillIcon::DrillHead,
	  true, StatId::Damage, 7.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BoreTempo, SkillBranch::Drill, L"정밀 천공", L"초당 채굴 횟수 +0.5",
	  { SkillLink(UpgradeId::HeavyBit), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 24, 1.62f,
	  90.f, 155.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.5f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Afterburner, SkillBranch::Drill, L"보조 추진기", L"이동 속도 +16, 연료 효율 +6%",
	  { SkillLink(UpgradeId::MoveSpeed), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 26, 1.64f,
	  90.f, 190.8f, 10.f, false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 16.f, 0.f, true, StatId::FuelEfficiency, 0.f, 0.06f, false, FeatureId::AreaBlast },

	{ UpgradeId::WideCut, SkillBranch::Drill, L"광역 절삭", L"폭발 반경 +6, 공격력 +3",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 30, 1.66f,
	  90.f, 172.9f, 10.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 6.f, 0.f, true, StatId::Damage, 3.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::TankReserve, SkillBranch::Drill, L"예비 연료통", L"최대 연료 +5초",
	  { SkillLink(UpgradeId::MoveSpeed), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.66f,
	  90.f, 208.7f, 10.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 5.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::ImpactLens, SkillBranch::Drill, L"충격 렌즈", L"치명타 확률 +5%",
	  { SkillLink(UpgradeId::BoreTempo), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 4, 1.8f,
	  52.f, 155.f, 10.f, false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.05f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::LongHaul, SkillBranch::Survey, L"장거리 탐사", L"최대 연료 +6초",
	  { SkillLink(UpgradeId::FuelTank), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 34, 1.7f,
	  52.f, 122.5f, 10.f, false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 6.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::LeanBurn, SkillBranch::Survey, L"절약 운전", L"연료 효율 +8%",
	  { SkillLink(UpgradeId::LongHaul), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 36, 1.7f,
	  52.f, 91.2f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FuelEfficiency, 0.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::PressureHull, SkillBranch::Survey, L"내압 장갑", L"깊이에 따른 추가 연료 소모량 8% 감소",
	  { SkillLink(UpgradeId::LongHaul), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 5, 1.8f,
	  52.f, 60.f, 10.f, false, SkillIcon::Hex,
	  true, StatId::PressureShield, 0.08f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Siphon, SkillBranch::Survey, L"연료 회수", L"광물을 깨면 연료를 회수합니다. 등급이 높을수록 더 많이 회수합니다.",
	  { SkillLink(UpgradeId::LeanBurn), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 6, 1.85f,
	  78.f, 78.f, 10.f, false, SkillIcon::Diamond,
	  true, StatId::FuelRefill, 0.12f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SwarmLink, SkillBranch::Drone, L"군집 제어", L"자동 채굴 드론 +1대",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 48, 1.85f,
	  124.f, -20.f, 10.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::HaulDrone, SkillBranch::Drone, L"운반 드론", L"자원 획득량 +12%",
	  { SkillLink(UpgradeId::SwarmLink), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 42, 1.72f,
	  90.f, -20.f, 10.f, false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.12f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CrystalSieve, SkillBranch::Drone, L"수정 선별기", L"수정 획득량 +15%",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 5, 1.8f,
	  90.f, 33.7f, 10.f, false, SkillIcon::Diamond,
	  true, StatId::CrystalYield, 0.15f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Escort, SkillBranch::Drone, L"호위 드론", L"드론 이동 속도 +28",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 30, 1.65f,
	  52.f, -20.f, 10.f, false, SkillIcon::DroneAi,
	  true, StatId::DroneSpeed, 28.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BayExpansion, SkillBranch::Drone, L"격납고 확장", L"자동 채굴 드론 +1대",
	  { SkillLink(UpgradeId::SwarmLink), kNoSkillLink, kNoSkillLink }, 3, Currency::Crystal, 8, 1.9f,
	  124.f, -6.f, 10.f, false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Capacitor, SkillBranch::Energy, L"축전기", L"연쇄 전격 대상 +1",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 38, 1.75f,
	  90.f, -112.1f, 10.f, false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BeamFocus, SkillBranch::Energy, L"광선 집중", L"채굴 사거리 +18",
	  { SkillLink(UpgradeId::LaserBeam), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 5, 1.8f,
	  90.f, -76.3f, 10.f, false, SkillIcon::Laser,
	  true, StatId::Range, 18.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::StormCell, SkillBranch::Energy, L"폭풍 전지", L"폭발 반경 +10",
	  { SkillLink(UpgradeId::ResonanceAmp), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 34, 1.7f,
	  124.f, -130.f, 10.f, false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 10.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::PulseCoil, SkillBranch::Energy, L"펄스 코일", L"초당 채굴 횟수 +0.6",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 28, 1.64f,
	  124.f, -74.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.6f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::RiftMiner, SkillBranch::Energy, L"균열 채굴", L"공격력 +8%",
	  { SkillLink(UpgradeId::SynAreaChain), kNoSkillLink, kNoSkillLink }, 5, Currency::Crystal, 6, 1.8f,
	  90.f, -58.4f, 10.f, false, SkillIcon::Nova,
	  true, StatId::Damage, 0.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::ArcRange, SkillBranch::Energy, L"전격 확장", L"연쇄 전격 사거리 +16",
	  { SkillLink(UpgradeId::Capacitor), kNoSkillLink, kNoSkillLink }, 4, Currency::Ore, 32, 1.68f,
	  90.f, -130.f, 10.f, false, SkillIcon::Bolt,
	  true, StatId::ChainRange, 16.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Overload, SkillBranch::Energy, L"과부하", L"초당 채굴 횟수 +0.45",
	  { SkillLink(UpgradeId::ArcRange), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 5, 1.8f,
	  52.f, -130.f, 10.f, false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.45f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::IonLens, SkillBranch::Energy, L"이온 렌즈", L"사거리 +12, 공격력 +4",
	  { SkillLink(UpgradeId::LaserBeam), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 7, 1.85f,
	  52.f, -98.8f, 10.f, false, SkillIcon::Laser,
	  true, StatId::Range, 12.f, 0.f, true, StatId::Damage, 4.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::NovaWell, SkillBranch::Energy, L"폭발 증폭", L"범위 피해 +10%",
	  { SkillLink(UpgradeId::SynAreaChain), kNoSkillLink, kNoSkillLink }, 4, Currency::Crystal, 6, 1.8f,
	  52.f, -67.5f, 10.f, false, SkillIcon::Nova,
	  true, StatId::AreaDamageRatio, 0.10f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OrbitBlades, SkillBranch::Drill, L"회전 칼날", L"기체 주위를 돌며 광물을 깨는 칼날 +1개",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 18, 1.75f,
	  124.f, 141.f, 10.f, false, SkillIcon::Orbit,
	  true, StatId::OrbitBladeCount, 1.f },

	{ UpgradeId::RicochetDrill, SkillBranch::Drill, L"반사 드릴", L"광물 사이를 튕기는 드릴을 한 번에 1개 더 발사합니다.",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, Currency::Ore, 24, 1.75f,
	  124.f, 211.f, 10.f, false, SkillIcon::Ricochet,
	  true, StatId::RicochetCount, 1.f },
}};

constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[static_cast<size_t>(id)];
}

constexpr const UpgradeDef& GetUpgradeDefByIndex(size_t index)
{
	return UPGRADE_TABLE[index];
}
