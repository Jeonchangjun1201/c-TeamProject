#include "Game/Domain/StatSheet.h"
#include <algorithm>

StatSheet::StatSheet()
{
	SetBase(StatId::Damage, 10.f);
	SetBase(StatId::FireRate, 3.5f);
	SetBase(StatId::MoveSpeed, 145.f);
	SetBase(StatId::Range, 95.f);
	SetBase(StatId::CritChance, 0.05f);
	SetBase(StatId::CritMultiplier, 1.75f);
	SetBase(StatId::AreaRadius, 28.f);
	SetBase(StatId::AreaDamageRatio, 0.35f);
	SetBase(StatId::ChainCount, 1.f);
	SetBase(StatId::ChainRange, 64.f);
	SetBase(StatId::ChainDecay, 0.72f);
	SetBase(StatId::DroneCount, 0.f);
	SetBase(StatId::DroneDamageRatio, 0.55f);
	SetBase(StatId::DroneSpeed, 130.f);
	SetBase(StatId::FuelCapacity, 14.f);
	SetBase(StatId::RewardMultiplier, 1.f);
	SetBase(StatId::FuelEfficiency, 1.f);
	SetBase(StatId::PressureShield, 0.f);
	SetBase(StatId::FuelRefill, 0.f);
	SetBase(StatId::RareLuck, 0.f);
	SetBase(StatId::DashCooldown, 0.f);
	SetBase(StatId::OverdriveDuration, 0.f);
	SetBase(StatId::ComboWindow, 0.f);
	SetBase(StatId::CrystalYield, 0.f);
	SetBase(StatId::ShardYield, 0.f);
	SetBase(StatId::OrbitCount, 0.f);
	SetBase(StatId::OrbitRadius, 36.f);
	SetBase(StatId::FieldRadius, 48.f);
	SetBase(StatId::ProjectileCount, 0.f);
	Bake();
}

void StatSheet::SetBase(StatId id, float value)
{
	m_entries[ToIndex(id)].base = value;
}

void StatSheet::AddFlat(StatId id, float delta)
{
	m_entries[ToIndex(id)].flat += delta;
}

void StatSheet::AddPercent(StatId id, float delta)
{
	m_entries[ToIndex(id)].addPct += delta;
}

void StatSheet::Multiply(StatId id, float factor)
{
	m_entries[ToIndex(id)].mult *= factor;
}

void StatSheet::Bake()
{
	for (auto& e : m_entries)
	{
		e.cached = (e.base + e.flat) * (1.f + e.addPct) * e.mult;
	}
	auto& crit = m_entries[ToIndex(StatId::CritChance)];
	crit.cached = std::clamp(crit.cached, 0.f, 0.95f);
}

float StatSheet::Get(StatId id) const
{
	return m_entries[ToIndex(id)].cached;
}
