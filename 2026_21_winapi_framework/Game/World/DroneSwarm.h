#pragma once
#include <functional>
#include "Vec2.h"
#include "Game/Domain/Interfaces.h"

class Drone;

class DroneSwarm
{
public:
	using SpawnCallback = std::function<Drone*(Vec2)>;

	static void SpawnForRun(const IStatReader& stats, Vec2 origin, const SpawnCallback& spawnFn);
};
