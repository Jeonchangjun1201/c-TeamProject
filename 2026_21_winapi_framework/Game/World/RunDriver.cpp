#include "pch.h"
#include "Game/World/RunDriver.h"
<<<<<<< Updated upstream
#include "Game/Data/DepthTable.h"

RunDriver::RunDriver(
	HitResolver& resolver,
	FuelTank& fuel,
	ComboOverdrive& overdrive,
	FollowCamera& camera,
	const IStatReader& stats,
	std::function<Vec2()> getTargetPos,
	std::function<Vec2()> getLookDir,
	int maxHitsPerFrame)
	: m_resolver(resolver)
	, m_fuel(fuel)
	, m_overdrive(overdrive)
	, m_camera(camera)
	, m_stats(stats)
	, m_getTargetPos(std::move(getTargetPos))
	, m_getLookDir(std::move(getLookDir))
	, m_maxHitsPerFrame(maxHitsPerFrame)
{
}

void RunDriver::FixedUpdate(float dt)
{
	m_resolver.Process(m_maxHitsPerFrame);
	m_overdrive.Tick(dt);

	const float distance = m_getTargetPos ? m_getTargetPos().Length() : 0.f;
	const float drain = FuelDrainPerSecond(
		distance,
		m_stats.Get(StatId::FuelEfficiency),
		m_stats.Get(StatId::PressureShield),
		m_overdrive.GetFuelDrainScale());
	m_fuel.Tick(dt, drain);

	if (m_getTargetPos && m_getLookDir)
	{
		m_camera.Follow(m_getTargetPos(), m_getLookDir(), dt);
	}
=======
#include "Game/Mining/HitResolver.h"

RunDriver::RunDriver(HitResolver& resolver)
	: m_resolver(resolver)
{
}

void RunDriver::FixedUpdate(float)
{
	m_resolver.Process();
>>>>>>> Stashed changes
}
