#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "Game/Common/GameTypes.h"

// Keep IDs in the same order as UPGRADE_TABLE.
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

struct UpgradeDef
{
	UpgradeId id = UpgradeId::DrillPower;
	const wchar_t* name = L"";
	const wchar_t* desc = L"";
	std::array<int, 3> parents = { kNoSkillLink, kNoSkillLink, kNoSkillLink };
	int maxLevel = 5;
	int64_t baseCost = 10;
	float growthRate = 1.6f;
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

constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{

	{ UpgradeId::DrillPower, L"채굴 드릴", L"드릴 끝을 갈아 기본 공격력을 높입니다.",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 8, 25, 1.55f,
	  false, SkillIcon::DrillHead,
	  true, StatId::Damage, 5.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FireRate, L"고속 모터", L"드릴이 더 자주 광물을 타격합니다.",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, 40, 1.6f,
	  false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.7f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::MoveSpeed, L"추진기", L"이동 속도가 빨라집니다.",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, 45, 1.6f,
	  false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 22.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::FuelTank, L"연료통", L"한 번에 싣는 연료가 늘어납니다.",
	  { SkillLink(UpgradeId::FireRate), kNoSkillLink, kNoSkillLink }, 6, 55, 1.62f,
	  false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 4.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::AreaBlast, L"충격파", L"광물을 때리면 주변 광물도 함께 맞습니다.",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, 65, 1.7f,
	  false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 8.f, 0.f, true, StatId::AreaDamageRatio, 0.08f, 0.f, true, FeatureId::AreaBlast },

	{ UpgradeId::ChainLightning, L"연쇄 번개", L"주기적으로 방전합니다. 광물을 깨면 번개가 옆으로 튑니다.",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, 130, 1.75f,
	  false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, true, StatId::ChainRange, 10.f, 0.f, true, FeatureId::ChainLightning },

	{ UpgradeId::ResonanceAmp, L"공명 폭발", L"공명석이 더 넓고 강하게 폭발합니다.",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 1, 90, 2.f,
	  false, SkillIcon::Diamond,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::ResonanceBurst },

	{ UpgradeId::LaserBeam, L"관통 광선", L"드릴 대신 일직선으로 광물을 관통하는 광선을 쏩니다.",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, 200, 2.f,
	  false, SkillIcon::Laser,
	  true, StatId::Range, 24.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::LaserBeam },

	{ UpgradeId::SynAreaChain, L"낙뢰 폭발", L"번개가 닿은 곳에 충격파가 퍼집니다.",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 1, 240, 2.f,
	  false, SkillIcon::Nova,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_AreaChain },

	{ UpgradeId::DroneBay, L"코어 굴착 드론", L"직접 타격한 코어를 우선 채굴합니다. 지정한 코어에는 3배 피해를 줍니다.",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, 120, 1.8f,
	  false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::DroneOverclock, L"드론 개조", L"드론이 더 빠르게 이동하고 강하게 타격합니다.",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, 32, 1.7f,
	  false, SkillIcon::DroneAi,
	  true, StatId::DroneDamageRatio, 0.12f, 0.f, true, StatId::DroneSpeed, 20.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SynChainDrone, L"번개 드론", L"드론으로 광물을 깨면 번개가 옮겨붙습니다. 연쇄 번개가 필요합니다.",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 1, 6, 2.f,
	  false, SkillIcon::ArcDrone,
	  false, StatId::Damage, 0.f, 0.f, false, StatId::Damage, 0.f, 0.f, true, FeatureId::Syn_ChainDrone },

	{ UpgradeId::CritModule, L"약점 조준", L"치명타가 더 자주 터지고 피해도 커집니다.",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 5, 26, 1.68f,
	  false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.06f, 0.f, true, StatId::CritMultiplier, 0.2f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OreRefinery, L"정제소", L"모든 광물에서 자원을 더 뽑아냅니다.",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, 40, 1.75f,
	  false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.18f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CoreSingularity, L"코어 분쇄", L"공격력과 자원 획득량이 함께 늘어납니다.",
	  { SkillLink(UpgradeId::FuelTank), SkillLink(UpgradeId::LaserBeam), SkillLink(UpgradeId::SynChainDrone) },
	  5, 5, 1.85f,
	  true, SkillIcon::Core,
	  true, StatId::Damage, 6.f, 0.15f, true, StatId::RewardMultiplier, 0.f, 0.20f, false, FeatureId::AreaBlast },

	{ UpgradeId::HeavyBit, L"강철날", L"묵직한 날로 타격 피해를 높입니다.",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 6, 22, 1.6f,
	  false, SkillIcon::DrillHead,
	  true, StatId::Damage, 7.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BoreTempo, L"쾌속 회전", L"드릴 회전을 높여 타격 간격을 줄입니다.",
	  { SkillLink(UpgradeId::HeavyBit), kNoSkillLink, kNoSkillLink }, 5, 24, 1.62f,
	  false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.5f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Afterburner, L"후방 분사", L"연료를 아끼면서 더 빠르게 이동합니다.",
	  { SkillLink(UpgradeId::MoveSpeed), kNoSkillLink, kNoSkillLink }, 5, 26, 1.64f,
	  false, SkillIcon::Thruster,
	  true, StatId::MoveSpeed, 16.f, 0.f, true, StatId::FuelEfficiency, 0.f, 0.06f, false, FeatureId::AreaBlast },

	{ UpgradeId::WideCut, L"넓은 날", L"타격 피해가 늘고 충격파가 멀리 퍼집니다.",
	  { SkillLink(UpgradeId::DrillPower), kNoSkillLink, kNoSkillLink }, 5, 30, 1.66f,
	  false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 6.f, 0.f, true, StatId::Damage, 3.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::TankReserve, L"예비 탱크", L"보조 탱크를 달아 연료를 더 싣습니다.",
	  { SkillLink(UpgradeId::MoveSpeed), kNoSkillLink, kNoSkillLink }, 5, 28, 1.66f,
	  false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 5.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::ImpactLens, L"급소 탐지", L"광물을 때릴 때 치명타 확률이 높아집니다.",
	  { SkillLink(UpgradeId::BoreTempo), kNoSkillLink, kNoSkillLink }, 5, 4, 1.8f,
	  false, SkillIcon::Crosshair,
	  true, StatId::CritChance, 0.05f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::LongHaul, L"장거리 탐사", L"대형 탱크로 탐사 시간을 늘립니다.",
	  { SkillLink(UpgradeId::FuelTank), kNoSkillLink, kNoSkillLink }, 5, 34, 1.7f,
	  false, SkillIcon::FuelCell,
	  true, StatId::FuelCapacity, 6.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::LeanBurn, L"연비 개선", L"같은 양의 연료로 더 멀리 갑니다.",
	  { SkillLink(UpgradeId::LongHaul), kNoSkillLink, kNoSkillLink }, 5, 36, 1.7f,
	  false, SkillIcon::Chevrons,
	  true, StatId::FuelEfficiency, 0.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::PressureHull, L"내압 장갑", L"깊은 곳에서 추가로 드는 연료가 줄어듭니다.",
	  { SkillLink(UpgradeId::LongHaul), kNoSkillLink, kNoSkillLink }, 5, 5, 1.8f,
	  false, SkillIcon::Hex,
	  true, StatId::PressureShield, 0.08f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Siphon, L"연료 회수", L"광물을 깨면 연료를 돌려받습니다. 희귀할수록 더 많이 회복합니다.",
	  { SkillLink(UpgradeId::LeanBurn), kNoSkillLink, kNoSkillLink }, 5, 6, 1.85f,
	  false, SkillIcon::Diamond,
	  true, StatId::FuelRefill, 0.12f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::SwarmLink, L"편대 확장", L"채굴 드론을 한 대 더 띄웁니다.",
	  { SkillLink(UpgradeId::DroneBay), kNoSkillLink, kNoSkillLink }, 4, 48, 1.85f,
	  false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::HaulDrone, L"화물칸", L"모든 자원의 획득량이 늘어납니다.",
	  { SkillLink(UpgradeId::SwarmLink), kNoSkillLink, kNoSkillLink }, 5, 42, 1.72f,
	  false, SkillIcon::Hex,
	  true, StatId::RewardMultiplier, 0.f, 0.12f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::CrystalSieve, L"보석 선별", L"수정과 에메랄드, 루비, 사파이어를 캐면 코인을 더 얻습니다.",
	  { SkillLink(UpgradeId::CritModule), kNoSkillLink, kNoSkillLink }, 5, 5, 1.8f,
	  false, SkillIcon::Diamond,
	  true, StatId::CrystalYield, 0.15f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Escort, L"드론 엔진", L"드론이 다음 광물에 더 빨리 도착합니다.",
	  { SkillLink(UpgradeId::DroneOverclock), kNoSkillLink, kNoSkillLink }, 4, 30, 1.65f,
	  false, SkillIcon::DroneAi,
	  true, StatId::DroneSpeed, 28.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BayExpansion, L"보조 격납고", L"드론 한 대가 편대에 합류합니다.",
	  { SkillLink(UpgradeId::SwarmLink), kNoSkillLink, kNoSkillLink }, 3, 8, 1.9f,
	  false, SkillIcon::DroneFrame,
	  true, StatId::DroneCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Capacitor, L"갈래 번개", L"한 번의 방전으로 더 많은 광물에 번개가 옮겨붙습니다.",
	  { SkillLink(UpgradeId::ChainLightning), kNoSkillLink, kNoSkillLink }, 4, 38, 1.75f,
	  false, SkillIcon::Bolt,
	  true, StatId::ChainCount, 1.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::BeamFocus, L"초점 조절", L"더 먼 광물까지 조준할 수 있습니다.",
	  { SkillLink(UpgradeId::LaserBeam), kNoSkillLink, kNoSkillLink }, 4, 5, 1.8f,
	  false, SkillIcon::Laser,
	  true, StatId::Range, 18.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::StormCell, L"폭발 확장", L"충격파가 더 넓게 퍼집니다.",
	  { SkillLink(UpgradeId::ResonanceAmp), kNoSkillLink, kNoSkillLink }, 4, 34, 1.7f,
	  false, SkillIcon::Shockwave,
	  true, StatId::AreaRadius, 10.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::PulseCoil, L"가속 코일", L"채굴 장치가 더 자주 발사됩니다.",
	  { SkillLink(UpgradeId::AreaBlast), kNoSkillLink, kNoSkillLink }, 5, 28, 1.64f,
	  false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.6f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::RiftMiner, L"광선 증폭", L"모든 채굴 장비의 공격력을 높입니다.",
	  { SkillLink(UpgradeId::SynAreaChain), kNoSkillLink, kNoSkillLink }, 5, 6, 1.8f,
	  false, SkillIcon::Nova,
	  true, StatId::Damage, 0.f, 0.08f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::ArcRange, L"긴 번개", L"더 멀리 떨어진 광물까지 번개가 이어집니다.",
	  { SkillLink(UpgradeId::Capacitor), kNoSkillLink, kNoSkillLink }, 4, 32, 1.68f,
	  false, SkillIcon::Bolt,
	  true, StatId::ChainRange, 16.f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::Overload, L"급속 충전", L"발사 대기 시간을 줄여 채굴 속도를 높입니다.",
	  { SkillLink(UpgradeId::ArcRange), kNoSkillLink, kNoSkillLink }, 4, 5, 1.8f,
	  false, SkillIcon::Chevrons,
	  true, StatId::FireRate, 0.45f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::IonLens, L"집광 렌즈", L"사거리가 늘고 공격력이 높아집니다.",
	  { SkillLink(UpgradeId::LaserBeam), kNoSkillLink, kNoSkillLink }, 4, 7, 1.85f,
	  false, SkillIcon::Laser,
	  true, StatId::Range, 12.f, 0.f, true, StatId::Damage, 4.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::NovaWell, L"폭발 강화", L"충격파에 휩쓸린 광물에 더 큰 피해를 줍니다.",
	  { SkillLink(UpgradeId::SynAreaChain), kNoSkillLink, kNoSkillLink }, 4, 6, 1.8f,
	  false, SkillIcon::Nova,
	  true, StatId::AreaDamageRatio, 0.10f, 0.f, false, StatId::Damage, 0.f, 0.f, false, FeatureId::AreaBlast },

	{ UpgradeId::OrbitBlades, L"채굴 채찍", L"좌우를 번갈아 휘둘러 한 줄의 광물을 타격합니다. 3레벨부터 양쪽을 동시에 칩니다.",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, 80, 1.75f,
	  false, SkillIcon::Orbit,
	  true, StatId::OrbitBladeCount, 1.f },

	{ UpgradeId::RicochetDrill, L"반사 드릴", L"광물에 맞으면 다음 표적으로 튕기는 드릴을 발사합니다.",
	  { kNoSkillLink, kNoSkillLink, kNoSkillLink }, 5, 100, 1.75f,
	  false, SkillIcon::Ricochet,
	  true, StatId::RicochetCount, 1.f },
}};

constexpr const UpgradeDef& GetUpgradeDef(UpgradeId id)
{
	return UPGRADE_TABLE[static_cast<size_t>(id)];
}
