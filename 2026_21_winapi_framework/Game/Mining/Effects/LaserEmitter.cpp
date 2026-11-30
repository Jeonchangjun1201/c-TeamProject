#include "pch.h"
#include "Game/Mining/Effects/LaserEmitter.h"

int LaserEmitter::Fire(
	Vec2 origin,
	Vec2 dir,
	float maxDistance,
	float thickness,
	float damage,
	bool isCrit,
	IHitQueue& queue,
	const IMineralQuery& query)
{
	m_scratch.clear();
	query.QueryRay(origin, dir, maxDistance, thickness, m_scratch);
	for (const auto& sample : m_scratch)
	{
		HitRequest req{};
		req.pos = sample.pos;
		req.target = sample.handle;
		req.damage = damage;
		req.source = HitSource::Laser;
		req.depth = 0;
		req.isCrit = isCrit;
		queue.Push(req);
	}
	return static_cast<int>(m_scratch.size());
}
