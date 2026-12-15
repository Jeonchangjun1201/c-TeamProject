#pragma once
#include <array>
#include "Game/Common/GameTypes.h"

enum class StatFormat : uint8_t
{
	Number = 0,
	Percent,
	Seconds,
};

struct StatDef
{
	StatId id = StatId::Damage;
	const wchar_t* name = L"";
	StatFormat flatFormat = StatFormat::Number;
};

constexpr std::array<StatDef, ToIndex(StatId::Count)> STAT_TABLE = {{
	{ StatId::Damage,            L"피해",           StatFormat::Number },
	{ StatId::FireRate,          L"채굴/초",        StatFormat::Number },
	{ StatId::MoveSpeed,         L"이동속도",       StatFormat::Number },
	{ StatId::Range,             L"채굴 사거리",    StatFormat::Number },
	{ StatId::CritChance,        L"치명 확률",      StatFormat::Percent },
	{ StatId::CritMultiplier,    L"치명 피해",      StatFormat::Percent },
	{ StatId::AreaRadius,        L"장판 반경",      StatFormat::Number },
	{ StatId::AreaDamageRatio,   L"장판 피해",      StatFormat::Percent },
	{ StatId::ChainCount,        L"연쇄 대상",      StatFormat::Number },
	{ StatId::ChainRange,        L"연쇄 거리",      StatFormat::Number },
	{ StatId::ChainDecay,        L"연쇄 유지",      StatFormat::Percent },
	{ StatId::DroneCount,        L"드론",           StatFormat::Number },
	{ StatId::DroneDamageRatio,  L"드론 피해",      StatFormat::Percent },
	{ StatId::DroneSpeed,        L"드론 속도",      StatFormat::Number },
	{ StatId::FuelCapacity,      L"연료",           StatFormat::Seconds },
	{ StatId::RewardMultiplier,  L"수익",           StatFormat::Percent },
	{ StatId::FuelEfficiency,    L"연료 효율",      StatFormat::Percent },
	{ StatId::PressureShield,    L"압력 보호",      StatFormat::Percent },
	{ StatId::FuelRefill,        L"파괴 시 연료",   StatFormat::Seconds },
	{ StatId::RareLuck,          L"희귀 운",        StatFormat::Percent },
	{ StatId::DashCooldown,      L"대시 쿨",        StatFormat::Seconds },
	{ StatId::OverdriveDuration, L"오버드라이브",   StatFormat::Seconds },
	{ StatId::ComboWindow,       L"콤보 창",        StatFormat::Seconds },
	{ StatId::CrystalYield,      L"수정 수익",      StatFormat::Percent },
	{ StatId::ShardYield,        L"파편 수익",      StatFormat::Percent },
	{ StatId::OrbitBladeCount,   L"궤도 칼날",      StatFormat::Number },
	{ StatId::OrbitRadius,       L"궤도 반경",      StatFormat::Number },
	{ StatId::SerpentLength,     L"뱀 길이",        StatFormat::Number },
}};

constexpr bool ValidateStatTable()
{
	for (size_t i = 0; i < STAT_TABLE.size(); ++i)
	{
		if (ToIndex(STAT_TABLE[i].id) != i)
			return false;
	}
	return true;
}
static_assert(ValidateStatTable(), "STAT_TABLE rows must follow StatId order");

constexpr const StatDef& GetStatDef(StatId id)
{
	return STAT_TABLE[ToIndex(id)];
}
