#include "pch.h"
#include "Game/World/FuelTank.h"

FuelTank::FuelTank(float maxFuel)
	: m_maxFuel(std::max(1.f, maxFuel))
	, m_remaining(std::max(1.f, maxFuel))
{
}

void FuelTank::Tick(float dt, float drainPerSecond)
{
	if (m_empty)
		return;
	m_remaining = std::max(0.f, m_remaining - dt * std::max(0.f, drainPerSecond));
	if (m_remaining <= 0.f)
	{
		m_empty = true;
		m_onEmpty.Emit();
	}
}

void FuelTank::Refill(float seconds)
{
	if (m_empty || seconds <= 0.f)
		return;
	m_remaining = std::min(m_maxFuel, m_remaining + seconds);
}

void FuelTank::ForceEmpty()
{
	if (m_empty)
		return;
	m_remaining = 0.f;
	m_empty = true;
	m_onEmpty.Emit();
}
