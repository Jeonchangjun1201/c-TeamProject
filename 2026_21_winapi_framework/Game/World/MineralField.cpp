#include "pch.h"
#include "Game/World/MineralField.h"
#include "Game/Data/DepthTable.h"
#include "Game/Data/MineralTable.h"
#include "Game/Domain/Formulas.h"
#include <random>

MineralField::MineralField(const IStatReader& stats, const ICamera& camera)
	: m_stats(stats)
	, m_camera(camera)
	, m_grid(40.f)
{
	for (size_t i = 0; i < ToIndex(MineralType::Count); ++i)
	{
		const auto& def = MINERAL_TABLE[i];
		m_brushes[i] = ::CreateSolidBrush(RGB(def.r, def.g, def.b));
		m_maxMineralRadius = std::max(m_maxMineralRadius, def.radius);
	}
	m_flashBrush = ::CreateSolidBrush(RGB(255, 255, 255));
	m_hpBgBrush = ::CreateSolidBrush(RGB(28, 30, 40));
	m_hpFgBrush = ::CreateSolidBrush(RGB(245, 95, 90));
	m_outlinePen = ::CreatePen(PS_SOLID, 1, RGB(22, 24, 34));

	PlaceCore();                 // Deep Core 1개 고정 매장
	StreamAround({ 0.f, 0.f });  // 시작 지점 주변 청크부터 광물 생성
}

MineralField::~MineralField()
{
	for (HBRUSH brush : m_brushes)
	{
		if (brush) ::DeleteObject(brush);
	}
	if (m_flashBrush) ::DeleteObject(m_flashBrush);
	if (m_hpBgBrush) ::DeleteObject(m_hpBgBrush);
	if (m_hpFgBrush) ::DeleteObject(m_hpFgBrush);
	if (m_outlinePen) ::DeleteObject(m_outlinePen);
}

uint64_t MineralField::PackChunk(int32_t cx, int32_t cy)
{
	return (static_cast<uint64_t>(static_cast<uint32_t>(cx)) << 32)
		| static_cast<uint64_t>(static_cast<uint32_t>(cy));
}

// 확률 테이블이 아니라 고정 깊이에 Core 하나만 둔다
void MineralField::PlaceCore()
{
	m_corePos = Vec2::FromAngle(DegToRad(-35.f)) * CORE_BURIAL_DISTANCE;
	m_coreHandle = AddMineral(m_corePos, MineralType::Core);
	m_coreAlive = m_coreHandle.IsValid();
}

MineralHandle MineralField::AddMineral(Vec2 pos, MineralType type)
{
	MineralEntity* entity = nullptr;
	const MineralHandle handle = m_pool.Alloc(entity);
	if (!handle.IsValid())
		return {};

	const MineralDef& def = GetMineralDef(type);
	const float dist = pos.Length();
	entity->pos = pos;
	entity->radius = def.radius;
	if (def.isCore)
		entity->maxHp = CORE_BURIAL_HP;
	else
		// 일반 광물 HP = 기본 * 종류 배수 * 깊이 배수
		entity->maxHp = 15.f * def.hpMultiplier * GetDepthHpMultiplier(dist);
	entity->hp = entity->maxHp;
	entity->type = type;
	m_grid.Insert(handle, pos);
	return handle;
}

// 청크 하나: 아직 안 만들었으면 거리 확률로 광물 몇 개 심는다
void MineralField::EnsureChunk(int32_t cx, int32_t cy)
{
	const uint64_t key = PackChunk(cx, cy);
	if (m_generatedChunks.contains(key))
		return;
	m_generatedChunks.insert(key);

	if (m_pool.AliveCount() + 8 >= MineralPool::CAPACITY)
		return;

	// 같은 청크는 항상 같은 결과가 나오게 좌표로 시드 고정
	std::mt19937 rng(static_cast<uint32_t>(cx * 73856093) ^ static_cast<uint32_t>(cy * 19349663) ^ 0xC0FFEEU);
	std::uniform_real_distribution<float> u01(0.f, 1.f);
	std::uniform_real_distribution<float> uOff(0.12f, 0.88f);

	const int slots = 2 + static_cast<int>(rng() % 3);
	const float luck = m_stats.Get(StatId::RareLuck);

	for (int i = 0; i < slots; ++i)
	{
		const Vec2 pos{
			(static_cast<float>(cx) + uOff(rng)) * kChunkSize,
			(static_cast<float>(cy) + uOff(rng)) * kChunkSize,
		};

		// 시작 지점 근처는 비워 둔다
		if (pos.LengthSquared() < 70.f * 70.f)
			continue;

		// Core 바로 위에는 다른 광물을 안 올린다
		if ((pos - m_corePos).LengthSquared() < 90.f * 90.f)
			continue;

		const float dist = pos.Length();
		const MineralType type = RollMineralAtDistance(dist, luck, u01(rng));
		AddMineral(pos, type);
	}
}

// 카메라(플레이어) 주변 청크만 생성해서 무한 맵처럼 확장한다
void MineralField::StreamAround(Vec2 center)
{
	const int32_t cx = static_cast<int32_t>(std::floor(center.x / kChunkSize));
	const int32_t cy = static_cast<int32_t>(std::floor(center.y / kChunkSize));

	for (int32_t y = cy - kStreamRadius; y <= cy + kStreamRadius; ++y)
	{
		for (int32_t x = cx - kStreamRadius; x <= cx + kStreamRadius; ++x)
			EnsureChunk(x, y);
	}
}

void MineralField::Update()
{
	const float dt = fDT;
	m_pool.ForEachAlive([&](MineralHandle, MineralEntity& e)
	{
		if (e.flashTimer > 0.f)
			e.flashTimer = std::max(0.f, e.flashTimer - dt);
	});

	StreamAround(m_camera.GetPos()); // 이동한 만큼 새 청크를 채운다
}

void MineralField::Render(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_outlinePen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brushes[0]);

	m_pool.ForEachAlive([&](MineralHandle, const MineralEntity& e)
	{
		if (!m_camera.IsVisible(e.pos, e.radius + 16.f))
			return;

		const Vec2 sc = m_camera.WorldToScreen(e.pos);

		HBRUSH useBrush = (e.flashTimer > 0.f) ? m_flashBrush : m_brushes[ToIndex(e.type)];
		::SelectObject(hdc, useBrush);
		// 프레임워크 Utils::DrawEllipse (중심 + 지름) 사용. 직접 Ellipse 좌표 계산하지 않음
		Utils::DrawEllipse(hdc, sc, { e.radius * 2.f, e.radius * 2.f });

		if (e.hp < e.maxHp)
		{
			const float barW = e.radius * 2.f;
			const float barH = 3.f;
			const float ratio = std::clamp(e.hp / std::max(1.f, e.maxHp), 0.f, 1.f);
			const Vec2 barCenter{ sc.x, sc.y - e.radius - 4.f - barH * 0.5f };
			RECT bg = Utils::MakeRect(barCenter, { barW, barH });
			::FillRect(hdc, &bg, m_hpBgBrush);
			RECT fg = bg;
			fg.right = fg.left + static_cast<LONG>(barW * ratio);
			::FillRect(hdc, &fg, m_hpFgBrush);
		}
	});

	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}

MineralSample MineralField::ToSample(MineralHandle handle, const MineralEntity& e)
{
	return MineralSample{ handle, e.pos, e.radius, e.type, e.hp, e.maxHp };
}

void MineralField::QueryCircle(
	Vec2 center,
	float radius,
	std::vector<MineralSample>& out,
	MineralHandle exclude) const
{
	const float pad = radius + m_maxMineralRadius;
	const auto candidates = m_grid.QueryRect(center.x - pad, center.y - pad, center.x + pad, center.y + pad);
	for (MineralHandle h : candidates)
	{
		if (h == exclude)
			continue;
		const MineralEntity* e = m_pool.Get(h);
		if (!e)
			continue;
		const float sumR = radius + e->radius;
		if ((e->pos - center).LengthSquared() <= sumR * sumR)
			out.push_back(ToSample(h, *e));
	}
}

void MineralField::QueryRay(
	Vec2 origin,
	Vec2 dir,
	float maxDistance,
	float thickness,
	std::vector<MineralSample>& out) const
{
	const Vec2 unitDir = dir.Normalized();
	if (unitDir.LengthSquared() <= FLT_EPSILON || maxDistance <= 0.f)
		return;

	const Vec2 end = origin + unitDir * maxDistance;
	const float pad = thickness + m_maxMineralRadius;
	const float minX = std::min(origin.x, end.x) - pad;
	const float maxX = std::max(origin.x, end.x) + pad;
	const float minY = std::min(origin.y, end.y) - pad;
	const float maxY = std::max(origin.y, end.y) + pad;

	const auto candidates = m_grid.QueryRect(minX, minY, maxX, maxY);
	for (MineralHandle h : candidates)
	{
		const MineralEntity* e = m_pool.Get(h);
		if (!e)
			continue;
		const Vec2 rel = e->pos - origin;
		const float proj = std::clamp(rel.Dot(unitDir), 0.f, maxDistance);
		const Vec2 closest = origin + unitDir * proj;
		const float maxR = thickness + e->radius;
		if ((e->pos - closest).LengthSquared() <= maxR * maxR)
			out.push_back(ToSample(h, *e));
	}
}

std::optional<MineralSample> MineralField::Nearest(
	Vec2 pos,
	float maxRadius,
	MineralHandle exclude) const
{
	std::optional<MineralSample> best;
	float bestDistSq = FLT_MAX;

	const float pad = maxRadius + m_maxMineralRadius;
	const auto candidates = m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad);
	for (MineralHandle h : candidates)
	{
		if (h == exclude)
			continue;
		const MineralEntity* e = m_pool.Get(h);
		if (!e)
			continue;
		const Vec2 delta = e->pos - pos;
		const float dSq = delta.LengthSquared();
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
	if (!e)
		return std::nullopt;
	return ToSample(handle, *e);
}

PushOutResult MineralField::ResolveBodyContact(Vec2 pos, float bodyRadius) const
{
	PushOutResult res{};
	float deepestPen = 0.f;

	const float pad = bodyRadius + m_maxMineralRadius + 2.f;
	const auto candidates = m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad);
	for (MineralHandle h : candidates)
	{
		const MineralEntity* e = m_pool.Get(h);
		if (!e)
			continue;
		const Vec2 diff = pos - e->pos;
		const float distSq = diff.LengthSquared();
		const float minDist = bodyRadius + e->radius;
		if (distSq <= minDist * minDist)
		{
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
	}
	return res;
}

std::optional<Vec2> MineralField::GetCoreWorldPos() const
{
	if (!m_coreAlive)
		return std::nullopt;
	return m_corePos;
}

HitResult MineralField::ApplyHit(const HitRequest& request)
{
	HitResult result{};
	MineralHandle target = request.target;
	if (!target.IsValid())
	{
		auto found = Nearest(request.pos, 22.f);
		if (!found.has_value())
			return result;
		target = found->handle;
	}

	MineralEntity* entity = m_pool.Get(target);
	if (!entity)
		return result;

	const float dmg = std::max(0.1f, request.damage);
	entity->hp -= dmg;
	entity->flashTimer = 0.06f;

	result.applied = true;
	result.hitPos = entity->pos;
	result.appliedDamage = dmg;

	if (entity->hp <= 0.f)
	{
		const MineralDef& def = GetMineralDef(entity->type);
		const float dist = entity->pos.Length();
		const float yieldBonus = 1.f + std::max(0.f, m_stats.Get(StatId::CrystalYield));
		// 보상 = 기본 * 스탯 배수 * 깊이 배수
		const float totalMult = m_stats.Get(StatId::RewardMultiplier)
			* yieldBonus
			* GetDepthRewardMultiplier(dist);
		const int64_t reward = Formulas::MineralReward(def.baseReward, totalMult);

		KillEvent ev{};
		ev.handle = target;
		ev.pos = entity->pos;
		ev.type = entity->type;
		ev.reward = reward;
		ev.damage = dmg;
		ev.source = request.source;
		ev.depth = request.depth;
		ev.isCore = def.isCore;

		if (def.isCore)
			m_coreAlive = false;

		const Vec2 removedPos = entity->pos;
		m_grid.Remove(target, removedPos);
		m_pool.Free(target);

		result.kill = ev;
	}
	return result;
}
