#pragma once
#include <vector>
#include "Vec2.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class LaserEmitter
{
public:
	void Fire(
		Vec2 origin,
		Vec2 dir,
		float maxDistance,
		float thickness,
		float damage,
		bool isCrit,
		IHitQueue& queue,
		const IMineralQuery& query);

private:
	std::vector<MineralSample> m_scratch;
};
