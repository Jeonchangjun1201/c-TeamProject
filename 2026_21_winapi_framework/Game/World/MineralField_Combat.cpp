#include "pch.h"
#include "Game/World/MineralField.h"
#include "Game/Data/DepthTable.h"
#include "Game/Data/MineralTable.h"
#include "Game/Domain/Formulas.h"

MineralSample MineralField::ToSample(MineralHandle handle, const MineralEntity& e)
{
	return MineralSample{ handle, e.pos, e.radius, e.type, e.hp, e.maxHp };
}

void MineralField::QueryCircle(Vec2 center, float radius, std::vector<MineralSample>& out, MineralHandle exclude) const
{
	const float pad = radius + m_maxMineralRadius;
	for (MineralHandle h : m_grid.QueryRect(center.x - pad, center.y - pad, center.x + pad, center.y + pad))
	{
		if (h == exclude) continue;
		const MineralEntity* e = m_pool.Get(h);
		if (!e) continue;
		const float sumR = radius + e->radius;
		if ((e->pos - center).LengthSquared() <= sumR * sumR)
			out.push_back(ToSample(h, *e));
	}
}

void MineralField::QueryRay(Vec2 origin, Vec2 dir, float maxDistance, float thickness, std::vector<MineralSample>& out) const
{
	const Vec2 unitDir = dir.Normalized();
	if (unitDir.LengthSquared() <= FLT_EPSILON || maxDistance <= 0.f)
		return;

	const Vec2 end = origin + unitDir * maxDistance;
	const float pad = thickness + m_maxMineralRadius;
	for (MineralHandle h : m_grid.QueryRect(
		std::min(origin.x, end.x) - pad, std::min(origin.y, end.y) - pad,
		std::max(origin.x, end.x) + pad, std::max(origin.y, end.y) + pad))
	{
		const MineralEntity* e = m_pool.Get(h);
		if (!e) continue;
		const float proj = std::clamp((e->pos - origin).Dot(unitDir), 0.f, maxDistance);
		const Vec2 closest = origin + unitDir * proj;
		const float maxR = thickness + e->radius;
		if ((e->pos - closest).LengthSquared() <= maxR * maxR)
			out.push_back(ToSample(h, *e));
	}
}

std::optional<MineralSample> MineralField::Nearest(Vec2 pos, float maxRadius, MineralHandle exclude) const
{
	std::optional<MineralSample> best;
	float bestDistSq = FLT_MAX;
	const float pad = maxRadius + m_maxMineralRadius;
	for (MineralHandle h : m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad))
	{
		if (h == exclude) continue;
		const MineralEntity* e = m_pool.Get(h);
		if (!e) continue;
		const float dSq = (e->pos - pos).LengthSquared();
		const float limit = maxRadius + e->radius;
		if (dSq <= limit * limit && dSq < bestDistSq)
		{
			bestDistSq = dSq;
			best = ToSample(h, *e);
		}
	}
	return best;
}

std::optional<MineralSample> MineralField::Get(MineralHandle handle) const
{
	const MineralEntity* e = m_pool.Get(handle);
	if (!e) return std::nullopt;
	return ToSample(handle, *e);
}

PushOutResult MineralField::ResolveBodyContact(Vec2 pos, float bodyRadius) const
{
	PushOutResult res{};
	float deepestPen = 0.f;
	const float pad = bodyRadius + m_maxMineralRadius + 2.f;
	for (MineralHandle h : m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad))
	{
		const MineralEntity* e = m_pool.Get(h);
		if (!e) continue;
		const Vec2 diff = pos - e->pos;
		const float distSq = diff.LengthSquared();
		const float minDist = bodyRadius + e->radius;
		if (distSq > minDist * minDist) continue;

		const float dist = std::sqrt(distSq);
		const Vec2 normal = (dist > FLT_EPSILON) ? (diff / dist) : Vec2{ 0.f, -1.f };
		const float pen = minDist - dist;
		res.correction += normal * pen;
		res.collided = true;
		if (pen > deepestPen)
		{
			deepestPen = pen;
			res.closestHit = h;
			res.hitPos = e->pos;
		}
	}
	return res;
}

std::optional<Vec2> MineralField::GetCoreWorldPos() const
{
	if (!m_coreAlive) return std::nullopt;
	return m_corePos;
}

bool MineralField::OverlapsExisting(Vec2 pos, float radius) const
{
	const float pad = radius + m_maxMineralRadius;
	for (MineralHandle h : m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad))
	{
		const MineralEntity* e = m_pool.Get(h);
		if (!e) continue;
		const float sumR = radius + e->radius;
		if ((e->pos - pos).LengthSquared() < sumR * sumR)
			return true;
	}
	return false;
}

HitResult MineralField::ApplyHit(const HitRequest& request)
{
	HitResult result{};
	MineralHandle target = request.target;
	if (!target.IsValid())
	{
		auto found = Nearest(request.pos, 22.f);
		if (!found) return result;
		target = found->handle;
	}

	MineralEntity* entity = m_pool.Get(target);
	if (!entity) return result;

	const float dmg = std::max(0.1f, request.damage);
	entity->hp -= dmg;
	entity->flashTimer = 0.08f;
	result.applied = true;
	result.hitPos = entity->pos;
	result.appliedDamage = dmg;

	if (entity->hp > 0.f)
		return result;

	const MineralDef& def = GetMineralDef(entity->type);
	const float mult = m_stats.Get(StatId::RewardMultiplier)
		* (1.f + std::max(0.f, m_stats.Get(StatId::CrystalYield)))
		* GetDepthRewardMultiplier(entity->pos.Length());

	KillEvent ev{};
	ev.handle = target;
	ev.pos = entity->pos;
	ev.type = entity->type;
	ev.reward = Formulas::MineralReward(def.baseReward, mult);
	ev.damage = dmg;
	ev.radius = entity->radius;
	ev.source = request.source;
	ev.depth = request.depth;
	ev.isCore = def.isCore;
	if (def.isCore)
		m_coreAlive = false;

	m_grid.Remove(target, entity->pos);
	m_pool.Free(target);
	result.kill = ev;
	return result;
}
