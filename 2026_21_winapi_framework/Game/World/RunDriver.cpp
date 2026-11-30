#include "pch.h"
#include "Game/World/RunDriver.h"

RunDriver::RunDriver(
	HitResolver& resolver,
	FuelTank& fuel,
	ComboOverdrive& overdrive,
	FollowCamera& camera,
	std::function<Vec2()> getTargetPos,
	std::function<Vec2()> getLookDir,
	int maxHitsPerFrame)
	: m_resolver(resolver)
	, m_fuel(fuel)
	, m_overdrive(overdrive)
	, m_camera(camera)
	, m_getTargetPos(std::move(getTargetPos))
	, m_getLookDir(std::move(getLookDir))
	, m_maxHitsPerFrame(maxHitsPerFrame)
{
}

void RunDriver::FixedUpdate(float dt)
{
	m_resolver.Process(m_maxHitsPerFrame);
	m_overdrive.Tick(dt);
	m_fuel.Tick(dt * m_overdrive.GetFuelDrainScale());
	if (m_getTargetPos && m_getLookDir)
	{
		m_camera.Follow(m_getTargetPos(), m_getLookDir(), dt);
	}
}
