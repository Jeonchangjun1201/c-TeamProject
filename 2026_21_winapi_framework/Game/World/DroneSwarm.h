#pragma once
#include <functional>
#include "Vec2.h"
#include "Game/Domain/StatSheet.h"

class Drone;

class DroneSwarm
{
public:
	using SpawnCallback = std::function<Drone*(Vec2)>;

	static void SpawnForRun(const StatSheet& stats, Vec2 origin, const SpawnCallback& spawnFn);
};
