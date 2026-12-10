#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include "Game/Common/GameTypes.h"

// 새 스킬 추가: 1) 여기 enum에 이름 추가  2) 아래 UPGRADE_TABLE에 같은 순서로 한 줄 추가
// Count는 실제 스킬이 아니라 개수를 세기 위한 값이다. DrillPower = 0부터 자동으로 1씩 증가한다.
enum class UpgradeId : uint8_t
{
	// 드릴 (왼쪽)
	DrillPower = 0,
	FireRate,
	MoveSpeed,
	HeavyBit,
	BoreTempo,
	ImpactLens,
	// 크리티컬 (오른쪽)
	CritModule,
	OreRefinery,
	CrystalSieve,
	// 빔 (위쪽)
	LaserBeam,
	BeamFocus,
	IonLens,
	// 스킬갯수
	Count
};

constexpr size_t UPGRADE_COUNT = static_cast<size_t>(UpgradeId::Count);
constexpr size_t ToIndex(UpgradeId id) { return static_cast<size_t>(id); } // enum 값을 배열 첨자로 바꾼다

// 스킬트리의 중심을 기준으로 계층에 따른 거리
// 각도 0은 오른쪽, 양수는 시계 방향이다. 화면의 Y가 아래로 커지기 때문이다.
constexpr float SKILL_TREE_ANCHOR_X = 340.f;
constexpr float SKILL_TREE_ANCHOR_Y = 184.f;
constexpr float SKILL_ORBIT_INNER = 52.f;
constexpr float SKILL_ORBIT_MANTLE = 90.f;
constexpr float SKILL_ORBIT_CRUST = 124.f;
constexpr float SKILL_ORBIT_RIM = 142.f;
constexpr float SKILL_NODE_RADIUS = 10.f;

// 레벨 1당 붙는 스탯 보너스. stat이 Count면 보너스 없음
struct StatBonus
{
	StatId stat = StatId::Count;
	float flat = 0.f;    // 고정 수치 증가 (예: 데미지 +5)
	float percent = 0.f; // 퍼센트 증가 (예: 데미지 +8% = 0.08)
};

struct UpgradeDef
{
	UpgradeId id = UpgradeId::DrillPower;
	const wchar_t* name = L"";           // 왼쪽 정보창에 뜨는 이름
	UpgradeId parent = UpgradeId::Count; // 선행 스킬. Count면 처음부터 열림

	int maxLevel = 5;
	Currency currency = Currency::Ore;   // 살 때 쓰는 재화
	int64_t baseCost = 10;               // 0 -> 1 살 때 기본 가격
	float growthRate = 1.6f;             // 레벨이 오를수록 가격이 곱해지는 비율

	float orbitRadius = 0.f;             // 중심에서 떨어진 거리
	float angleDeg = 0.f;                // 그 궤도 위에서의 각도

	StatBonus bonus1{};
	StatBonus bonus2{};
	FeatureId feature = FeatureId::Count; // 해금 기능. Count면 없음
};

// 안 적은 항목은 위 기본값이 들어감.
// 예: parent를 안 적으면 Count(처음부터 열림), bonus2를 안 적으면 두 번째 스탯 없음
constexpr std::array<UpgradeDef, UPGRADE_COUNT> UPGRADE_TABLE = {{
	// ---------- 드릴 ----------
	{ .id = UpgradeId::DrillPower, .name = L"Drill Head",
	  .maxLevel = 8, .currency = Currency::Ore, .baseCost = 12, .growthRate = 1.55f,
	  .orbitRadius = SKILL_ORBIT_CRUST, .angleDeg = 169.f,
	  .bonus1 = { StatId::Damage, 5.f, 0.08f } },
	  // 이름 Drill Head
	  // 부모 없음 = 시작하자 마자 해금됨
	  // 최대 8레벨
	  // 구매 재화는 Ore로 삼
	  // 첫 구매 재화 12개
	  // 이후 1.55 ^ 레벨 로 비싸짐
	  // 바깥 궤도(124)= 거리, 각도 169도 = 왼쪽 아래쪽
	  // 레벨마다 Damage flat(고정 수치) + 5, percent + 0.08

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

	// ---------- 크리티컬 ----------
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

	// ---------- 빔 ---------- 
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

// 표의 순서가 enum 순서와 다르면 컴파일 에러로 알려줌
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
	return UPGRADE_TABLE[ToIndex(id)]; // id로 표의 한 줄을 꺼낸다
}

constexpr bool HasParent(const UpgradeDef& def)
{
	return def.parent != UpgradeId::Count; // Count가 아니면 선행 스킬이 있다
}
