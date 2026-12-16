#pragma once
#include <vector>
#include "Vec2.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"

class LaserEmitter
{
public:
	int Fire(
		Vec2 origin,
		Vec2 dir,
		float maxDistance,
		float thickness,
		float damage,
		bool isCrit,
		HitQueue& queue,
		const MineralField& query);

private:
	std::vector<MineralSample> m_scratch;
};
