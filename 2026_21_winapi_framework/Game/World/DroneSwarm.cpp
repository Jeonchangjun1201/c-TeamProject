#include "pch.h"
#include "Game/World/DroneSwarm.h"
#include "Game/World/Drone.h"

void DroneSwarm::SpawnForRun(const IStatReader& stats, Vec2 origin, const SpawnCallback& spawnFn)
{
	const int count = std::clamp(static_cast<int>(stats.Get(StatId::DroneCount)), 0, 32);
	if (count <= 0 || !spawnFn)
		return;

	for (int i = 0; i < count; ++i)
	{
		const float angle = (2.f * PI * static_cast<float>(i)) / static_cast<float>(count);
		const Vec2 offset = Vec2::FromAngle(angle) * 26.f;
		spawnFn(origin + offset);
	}
}
