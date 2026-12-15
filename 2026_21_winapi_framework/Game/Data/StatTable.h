#pragma once
#include <array>
#include "Game/Common/GameTypes.h"

enum class StatFormat : uint8_t
{
	Number = 0,   // +5 Damage
	Percent,      // flat 0.04 shown as +4% Crit Chance
	Seconds,      // +6.0s Fuel
};

struct StatDef
{
	StatId id = StatId::Damage;
	const wchar_t* name = L"";
	StatFormat flatFormat = StatFormat::Number;
};

constexpr std::array<StatDef, ToIndex(StatId::Count)> STAT_TABLE = {{
	{ StatId::Damage,            L"Damage",            StatFormat::Number },
	{ StatId::FireRate,          L"Mining Rate/s",     StatFormat::Number },
	{ StatId::MoveSpeed,         L"Move Speed",        StatFormat::Number },
	{ StatId::Range,             L"Mining Range",      StatFormat::Number },
	{ StatId::CritChance,        L"Crit Chance",       StatFormat::Percent },
	{ StatId::CritMultiplier,    L"Crit Damage",       StatFormat::Percent },
	{ StatId::AreaRadius,        L"Blast Radius",      StatFormat::Number },
	{ StatId::AreaDamageRatio,   L"Blast Damage",      StatFormat::Percent },
	{ StatId::ChainCount,        L"Chain Targets",     StatFormat::Number },
	{ StatId::ChainRange,        L"Chain Range",       StatFormat::Number },
	{ StatId::ChainDecay,        L"Chain Retention",   StatFormat::Percent },
	{ StatId::DroneCount,        L"Drones",            StatFormat::Number },
	{ StatId::DroneDamageRatio,  L"Drone Damage",      StatFormat::Percent },
	{ StatId::DroneSpeed,        L"Drone Speed",       StatFormat::Number },
	{ StatId::FuelCapacity,      L"Fuel",              StatFormat::Seconds },
	{ StatId::RewardMultiplier,  L"Yield",             StatFormat::Percent },
	{ StatId::FuelEfficiency,    L"Fuel Efficiency",   StatFormat::Percent },
	{ StatId::PressureShield,    L"Pressure Shield",   StatFormat::Percent },
	{ StatId::FuelRefill,        L"Fuel per Break",    StatFormat::Seconds },
	{ StatId::RareLuck,          L"Rare Luck",         StatFormat::Percent },
	{ StatId::DashCooldown,      L"Dash Cooldown",     StatFormat::Seconds },
	{ StatId::OverdriveDuration, L"Overdrive Time",    StatFormat::Seconds },
	{ StatId::ComboWindow,       L"Combo Window",      StatFormat::Seconds },
	{ StatId::CrystalYield,      L"Crystal Yield",     StatFormat::Percent },
	{ StatId::ShardYield,        L"Shard Yield",       StatFormat::Percent },
	{ StatId::OrbitCount,        L"Orbit Blades",      StatFormat::Number },
	{ StatId::OrbitRadius,       L"Orbit Radius",      StatFormat::Number },
	{ StatId::FieldRadius,       L"Field Radius",      StatFormat::Number },
	{ StatId::ProjectileCount,   L"Projectiles",       StatFormat::Number },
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
