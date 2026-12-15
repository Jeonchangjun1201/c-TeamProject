#include "pch.h"
#include "Game/World/MineralField.h"
#include <random>
#include "Game/Data/DepthTable.h"
#include "Game/Data/MineralTable.h"
<<<<<<< Updated upstream
#include "Game/Domain/Formulas.h"

namespace
{
	constexpr float ORIGIN_SAFE_RADIUS = 74.f;
	constexpr int LOAD_CHUNK_RADIUS = 2;   // 5x5 chunks around camera (~1100x1100px)
	constexpr int UNLOAD_CHUNK_RADIUS = 3; // hysteresis to avoid thrashing

	uint32_t NextRand(uint32_t& state)
	{
		state ^= state << 13;
		state ^= state >> 17;
		state ^= state << 5;
		return state;
	}

	float Rand01(uint32_t& state)
	{
		return static_cast<float>(NextRand(state) & 0x00FFFFFF) / static_cast<float>(0x01000000);
	}
}
=======
#include "Game/Data/RarityTable.h"
#include <random>
>>>>>>> Stashed changes

MineralField::MineralField(const IStatReader& stats, const ICamera& camera)
	: m_stats(stats)
	, m_camera(camera)
	, m_grid(40.f)
{
<<<<<<< Updated upstream
	std::random_device rd;
	m_runSeed = (static_cast<uint64_t>(rd()) << 32) ^ static_cast<uint64_t>(rd()) ^ 0x9E3779B97F4A7C15ULL;

=======
>>>>>>> Stashed changes
	for (size_t i = 0; i < ToIndex(MineralType::Count); ++i)
	{
		const auto& def = MINERAL_TABLE[i];
		m_brushes[i] = ::CreateSolidBrush(RGB(def.r, def.g, def.b));
	}
	m_flashBrush = ::CreateSolidBrush(RGB(255, 255, 255));
	m_hpBgBrush = ::CreateSolidBrush(RGB(28, 30, 40));
	m_hpFgBrush = ::CreateSolidBrush(RGB(245, 95, 90));
	m_outlinePen = ::CreatePen(PS_SOLID, 1, RGB(22, 24, 34));
<<<<<<< Updated upstream
	m_coreRingPen = ::CreatePen(PS_SOLID, 2, RGB(255, 130, 80));
	m_resonancePen = ::CreatePen(PS_SOLID, 1, RGB(255, 165, 255));

	uint32_t rng = static_cast<uint32_t>(m_runSeed ^ (m_runSeed >> 32));
	if (rng == 0) rng = 1337;
	const float coreAngle = Rand01(rng) * 2.f * PI;
	m_corePos = Vec2::FromAngle(coreAngle) * CORE_BURIAL_DISTANCE;
	SpawnCoreCluster(m_corePos, CORE_BURIAL_HP);

	UpdateChunksAround(m_camera.GetPos());
=======
	m_flashBrush = ::CreateSolidBrush(RGB(255, 255, 255));

	PlaceCore();
	PlaceFragmentCores();
	for (int32_t y = -kGenRadius; y <= kGenRadius; ++y)
		for (int32_t x = -kGenRadius; x <= kGenRadius; ++x)
			EnsureChunk(x, y);
>>>>>>> Stashed changes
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
<<<<<<< Updated upstream
	if (m_coreRingPen) ::DeleteObject(m_coreRingPen);
	if (m_resonancePen) ::DeleteObject(m_resonancePen);
}

int64_t MineralField::PackChunk(int32_t cx, int32_t cy)
=======
	if (m_flashBrush) ::DeleteObject(m_flashBrush);
}

uint64_t MineralField::PackChunk(int32_t cx, int32_t cy)
>>>>>>> Stashed changes
{
	return (static_cast<int64_t>(cx) << 32) | static_cast<uint32_t>(cy);
}

<<<<<<< Updated upstream
uint64_t MineralField::HashU64(uint64_t a, uint64_t b)
{
	uint64_t h = a ^ (b + 0x9E3779B97F4A7C15ULL + (a << 6) + (a >> 2));
	h ^= (h >> 33);
	h *= 0xFF51AFD7ED558CCDULL;
	h ^= (h >> 33);
	h *= 0xC4CEB9FE1A85EC53ULL;
	h ^= (h >> 33);
	return h;
}

void MineralField::SpawnCoreCluster(Vec2 corePos, float coreHp)
{
	const uint64_t coreId = HashU64(m_runSeed, 0xC0DE0000ULL);
	if (TryAddMineral(corePos, MineralType::Core, coreHp, INT64_MIN, coreId, true, nullptr))
	{
		// Find the newly allocated core handle
		m_pool.ForEachAlive([this](MineralHandle h, const MineralEntity& e)
		{
			if (e.isPersistentCore)
				m_coreHandle = h;
		});
=======
void MineralField::PlaceCore()
{
	m_corePos = Vec2::FromAngle(DegToRad(-35.f)) * CORE_BURIAL_DISTANCE;
	m_coreHandle = AddMineral(m_corePos, MineralType::Core);
	m_coreAlive = m_coreHandle.IsValid();
}

MineralHandle MineralField::AddMineral(Vec2 pos, MineralType type)
{
	MineralEntity* e = nullptr;
	const MineralHandle h = m_pool.Alloc(e);
	if (!h.IsValid())
		return {};

	const MineralDef& def = GetMineralDef(type);
	const float dist = pos.Length();
	const float sizeScale = (def.isCore || def.isSpecialCore)
		? 1.f
		: GetDistanceSizeScale(dist);
	e->pos = pos;
	e->radius = def.radius * sizeScale;
	e->maxHp = def.isCore
		? CORE_BURIAL_HP
		: 15.f * def.hpMultiplier * GetDepthHpMultiplier(dist) * (0.85f + 0.15f * sizeScale);
	e->hp = e->maxHp;
	e->type = type;
	m_grid.Insert(h, pos);

	if (m_onMineralSeen)
		m_onMineralSeen(type, e->radius);
	return h;
}

void MineralField::PlaceFragmentCores()
{
	const Vec2 spots[] = {
		Vec2::FromAngle(DegToRad(15.f)) * 400.f,
		Vec2::FromAngle(DegToRad(40.f)) * 640.f,
		Vec2::FromAngle(DegToRad(160.f)) * 980.f,
		Vec2::FromAngle(DegToRad(-110.f)) * 1240.f,
	};
	for (const Vec2& pos : spots)
		AddMineral(pos, MineralType::FragmentCore);
}

void MineralField::EnsureChunk(int32_t cx, int32_t cy)
{
	const uint64_t key = PackChunk(cx, cy);
	if (!m_generatedChunks.insert(key).second)
		return;
	if (m_pool.AliveCount() + 8 >= MineralPool::CAPACITY)
		return;

	std::mt19937 rng{ std::random_device{}() };
	std::uniform_real_distribution<float> u01(0.f, 1.f);
	std::uniform_real_distribution<float> uOff(0.12f, 0.88f);
	const int count = 2 + static_cast<int>(rng() % 3);

	for (int i = 0; i < count; ++i)
	{
		bool placed = false;
		for (int attempt = 0; attempt < 8 && !placed; ++attempt)
		{
			const Vec2 pos{
				(static_cast<float>(cx) + uOff(rng)) * kChunkSize,
				(static_cast<float>(cy) + uOff(rng)) * kChunkSize,
			};
			if (pos.LengthSquared() < 70.f * 70.f)
				continue;
			if ((pos - m_corePos).LengthSquared() < 90.f * 90.f)
				continue;

			const MineralType type = RollMineralAtDistance(pos.Length(), u01(rng));
			const float radius = GetMineralDef(type).radius;
			if (OverlapsExisting(pos, radius))
				continue;

			AddMineral(pos, type);
			placed = true;
		}
>>>>>>> Stashed changes
	}

	// Protective crust shell ring around the Core (feels like cracking open a planetary core)
	constexpr int SHELL_COUNT = 12;
	for (int i = 0; i < SHELL_COUNT; ++i)
	{
		const float angle = (2.f * PI * static_cast<float>(i)) / static_cast<float>(SHELL_COUNT);
		const Vec2 p = corePos + Vec2::FromAngle(angle) * 46.f;
		const MineralType shellType = (i % 3 == 0) ? MineralType::Resonance
			: ((i % 2 == 0) ? MineralType::Crystal : MineralType::Iron);
		const uint64_t pid = HashU64(m_runSeed, 0xC0DE0100ULL + static_cast<uint64_t>(i));
		TryAddMineral(p, shellType, 0.f, INT64_MIN, pid, false, nullptr);
	}
}

MineralType MineralField::RollTypeForDistance(float dist, uint32_t& rngState) const
{
	const float luck = std::max(0.f, m_stats.Get(StatId::RareLuck));
	return RollMineralAtDistance(dist, luck, Rand01(rngState));
}

bool MineralField::IsOverlappingExisting(Vec2 pos, float radius) const
{
	bool blocked = false;
	const float searchR = radius + m_maxMineralRadius + 2.f;
	m_grid.QueryRect(pos.x - searchR, pos.y - searchR, pos.x + searchR, pos.y + searchR,
		[&](MineralHandle h)
		{
			if (blocked) return;
			const MineralEntity* other = m_pool.Get(h);
			if (!other) return;
			const float minDist = radius + other->radius + 2.f;
			if ((other->pos - pos).LengthSquared() < minDist * minDist)
				blocked = true;
		});
	return blocked;
}

bool MineralField::TryAddMineral(
	Vec2 pos,
	MineralType type,
	float hpOverride,
	int64_t chunkKey,
	uint64_t persistentId,
	bool isPersistentCore,
	std::vector<MineralHandle>* chunkBucket)
{
	if (m_brokenIds.contains(persistentId))
		return false;

	const MineralDef& def = GetMineralDef(type);
	if (!isPersistentCore && pos.LengthSquared() < (ORIGIN_SAFE_RADIUS + def.radius) * (ORIGIN_SAFE_RADIUS + def.radius))
		return false;

	if (!isPersistentCore && IsOverlappingExisting(pos, def.radius))
		return false;

	MineralEntity* entity = nullptr;
	MineralHandle handle = m_pool.Alloc(entity);
	if (!handle.IsValid() || entity == nullptr)
		return false;

	const float dist = pos.Length();
	const float depthHp = isPersistentCore ? 1.f : GetDepthHpMultiplier(dist);
	const float baseHp = 15.f * def.hpMultiplier * depthHp;
	const float finalHp = (hpOverride > 0.f) ? hpOverride : baseHp;

	entity->pos = pos;
	entity->radius = def.radius + (isPersistentCore ? 0.f : std::min(3.5f, dist / 650.f));
	entity->hp = finalHp;
	entity->maxHp = finalHp;
	entity->flashTimer = 0.f;
	entity->depthRewardMult = GetDepthRewardMultiplier(dist);
	entity->chunkKey = chunkKey;
	entity->persistentId = persistentId;
	entity->type = type;
	entity->isPersistentCore = isPersistentCore;

	m_grid.Insert(handle, entity->pos);
	if (chunkBucket)
		chunkBucket->push_back(handle);
	return true;
}

void MineralField::LoadChunk(int32_t cx, int32_t cy)
{
	const int64_t key = PackChunk(cx, cy);
	if (m_loadedChunks.contains(key))
		return;

	std::vector<MineralHandle> bucket;
	bucket.reserve(24);

	const uint64_t chunkHash = HashU64(m_runSeed, static_cast<uint64_t>(key));
	uint32_t rng = static_cast<uint32_t>(chunkHash ^ (chunkHash >> 32));
	if (rng == 0) rng = 98765;

	const float baseX = static_cast<float>(cx) * CHUNK_SIZE;
	const float baseY = static_cast<float>(cy) * CHUNK_SIZE;
	const float chunkDist = Vec2{ baseX + CHUNK_SIZE * 0.5f, baseY + CHUNK_SIZE * 0.5f }.Length();

	// A richer pocket than the surrounding rock, so a vein is worth the fuel to reach it.
	if (Rand01(rng) < 0.22f + std::min(0.18f, chunkDist / 4000.f))
	{
		const Vec2 pocketCenter{ baseX + (0.25f + Rand01(rng) * 0.5f) * CHUNK_SIZE,
								 baseY + (0.25f + Rand01(rng) * 0.5f) * CHUNK_SIZE };
		const int pocketCount = 4 + static_cast<int>(NextRand(rng) % 3);
		const float pocketDist = pocketCenter.Length() + 420.f;
		for (int p = 0; p < pocketCount; ++p)
		{
			const float a = (2.f * PI * static_cast<float>(p)) / static_cast<float>(pocketCount) + Rand01(rng) * 0.4f;
			const float r = (p == 0) ? 0.f : (20.f + Rand01(rng) * 14.f);
			const Vec2 pos = pocketCenter + Vec2::FromAngle(a) * r;
			const MineralType t = RollTypeForDistance(pocketDist, rng);
			const uint64_t pid = HashU64(chunkHash, 1000ULL + static_cast<uint64_t>(p));
			TryAddMineral(pos, t, 0.f, key, pid, false, &bucket);
		}
	}

	constexpr int kMineralsPerChunk = 16;
	for (int i = 0; i < kMineralsPerChunk; ++i)
	{
		const float x = baseX + (0.06f + Rand01(rng) * 0.88f) * CHUNK_SIZE;
		const float y = baseY + (0.06f + Rand01(rng) * 0.88f) * CHUNK_SIZE;
		const Vec2 pos{ x, y };
		const MineralType type = RollTypeForDistance(pos.Length(), rng);
		const uint64_t pid = HashU64(chunkHash, static_cast<uint64_t>(i));
		TryAddMineral(pos, type, 0.f, key, pid, false, &bucket);
	}

	m_loadedChunks.emplace(key, std::move(bucket));
}

void MineralField::UnloadChunk(int64_t chunkKey)
{
	auto it = m_loadedChunks.find(chunkKey);
	if (it == m_loadedChunks.end())
		return;

	for (MineralHandle h : it->second)
	{
		const MineralEntity* e = m_pool.Get(h);
		if (!e || e->isPersistentCore)
			continue;
		m_grid.Remove(h, e->pos);
		m_pool.Free(h);
	}
	m_loadedChunks.erase(it);
}

void MineralField::UpdateChunksAround(Vec2 centerPos)
{
	const int32_t cx = static_cast<int32_t>(std::floor(centerPos.x / CHUNK_SIZE));
	const int32_t cy = static_cast<int32_t>(std::floor(centerPos.y / CHUNK_SIZE));
	if (cx == m_lastCenterCx && cy == m_lastCenterCy)
		return;

	m_lastCenterCx = cx;
	m_lastCenterCy = cy;

	// Unload far chunks first to free pool slots before loading new chunks
	std::vector<int64_t> toUnload;
	for (const auto& [key, _] : m_loadedChunks)
	{
		const int32_t kCx = static_cast<int32_t>(key >> 32);
		const int32_t kCy = static_cast<int32_t>(static_cast<uint32_t>(key & 0xFFFFFFFFULL));
		if (std::abs(kCx - cx) > UNLOAD_CHUNK_RADIUS || std::abs(kCy - cy) > UNLOAD_CHUNK_RADIUS)
		{
			toUnload.push_back(key);
		}
	}
	for (int64_t key : toUnload)
		UnloadChunk(key);

	for (int32_t dy = -LOAD_CHUNK_RADIUS; dy <= LOAD_CHUNK_RADIUS; ++dy)
	{
		for (int32_t dx = -LOAD_CHUNK_RADIUS; dx <= LOAD_CHUNK_RADIUS; ++dx)
		{
			LoadChunk(cx + dx, cy + dy);
		}
	}
}

void MineralField::Update()
{
	const float dt = fDT;
	m_animTime += dt;

	UpdateChunksAround(m_camera.GetPos());

	m_pool.ForEachAlive([dt](MineralHandle, MineralEntity& e)
	{
		if (e.flashTimer > 0.f)
			e.flashTimer = std::max(0.f, e.flashTimer - dt);
	});
}

void MineralField::StreamChunksAround(Vec2 worldPos)
{
	const int32_t cx = static_cast<int32_t>(std::floor(worldPos.x / kChunkSize));
	const int32_t cy = static_cast<int32_t>(std::floor(worldPos.y / kChunkSize));
	for (int32_t y = cy - kStreamRadius; y <= cy + kStreamRadius; ++y)
		for (int32_t x = cx - kStreamRadius; x <= cx + kStreamRadius; ++x)
			EnsureChunk(x, y);
}

void MineralField::Update()
{
	StreamChunksAround(m_camera.GetPos());

	m_pool.ForEachAlive([&](MineralHandle, MineralEntity& e)
	{
		if (e.flashTimer > 0.f)
			e.flashTimer = std::max(0.f, e.flashTimer - fDT);
	});
}

void MineralField::Render(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_outlinePen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brushes[0]);

	const float pulse = 0.5f + 0.5f * std::sin(m_animTime * 6.5f);

	m_pool.ForEachAlive([&](MineralHandle, const MineralEntity& e)
	{
		if (!m_camera.IsVisible(e.pos, e.radius + 16.f))
			return;

		const Vec2 sc = m_camera.WorldToScreen(e.pos);
<<<<<<< Updated upstream

		if (e.type == MineralType::Core)
		{
			// Pulsing planetary core aura
			HPEN prevP = (HPEN)::SelectObject(hdc, m_coreRingPen);
			HBRUSH prevB = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
			const float auraR = e.radius + 5.f + pulse * 5.f;
			Utils::DrawEllipse(hdc, sc, { auraR * 2.f, auraR * 2.f });
			::SelectObject(hdc, prevB);
			::SelectObject(hdc, prevP);
		}
		else if (e.type == MineralType::Resonance)
		{
			HPEN prevP = (HPEN)::SelectObject(hdc, m_resonancePen);
			HBRUSH prevB = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
			const float ringR = e.radius + 2.f + pulse * 2.5f;
			Utils::DrawEllipse(hdc, sc, { ringR * 2.f, ringR * 2.f });
			::SelectObject(hdc, prevB);
			::SelectObject(hdc, prevP);
		}

		HBRUSH useBrush = (e.flashTimer > 0.f) ? m_flashBrush : m_brushes[ToIndex(e.type)];
		::SelectObject(hdc, useBrush);

		const int l = static_cast<int>(sc.x - e.radius);
		const int t = static_cast<int>(sc.y - e.radius);
		const int r = static_cast<int>(sc.x + e.radius);
		const int b = static_cast<int>(sc.y + e.radius);
		::Ellipse(hdc, l, t, r, b);

		if (e.hp < e.maxHp || e.type == MineralType::Core)
		{
			const float barW = (e.type == MineralType::Core) ? 62.f : e.radius * 2.f;
			const float barH = (e.type == MineralType::Core) ? 5.f : 3.f;
			const float ratio = std::clamp(e.hp / std::max(1.f, e.maxHp), 0.f, 1.f);
			const int bx = static_cast<int>(sc.x - barW * 0.5f);
			const int by = static_cast<int>(sc.y - e.radius - barH - 4.f);

			RECT bg{ bx, by, bx + static_cast<int>(barW), by + static_cast<int>(barH) };
			::FillRect(hdc, &bg, m_hpBgBrush);
			RECT fg{ bx, by, bx + static_cast<int>(barW * ratio), by + static_cast<int>(barH) };
			::FillRect(hdc, &fg, m_hpFgBrush);
		}
=======
		const Rarity rarity = GetMineralDef(e.type).rarity;
		const int penW = 1 + static_cast<int>(ToIndex(rarity) / 2);
		HPEN rarityPen = ::CreatePen(PS_SOLID, penW, RGB(
			GetRarityDef(rarity).r, GetRarityDef(rarity).g, GetRarityDef(rarity).b));
		::SelectObject(hdc, rarityPen);
		::SelectObject(hdc, e.flashTimer > 0.f ? m_flashBrush : m_brushes[ToIndex(e.type)]);

		const float punch = e.flashTimer > 0.f ? 1.12f : 1.f;
		const float drawR = e.radius * punch;
		Utils::DrawEllipse(hdc, sc, { drawR * 2.f, drawR * 2.f });

		// 간단한 HP 균열: 70%↓ 대각 1줄, 35%↓ 십자 2줄
		const float hpRatio = e.hp / std::max(1.f, e.maxHp);
		if (hpRatio < 0.70f)
		{
			const bool isCore = GetMineralDef(e.type).isCore;
			HPEN crackPen = ::CreatePen(PS_SOLID, isCore ? 2 : 1, RGB(55, 30, 30));
			HPEN prev = (HPEN)::SelectObject(hdc, crackPen);
			const float r = drawR * 0.72f;
			Utils::DrawLine(hdc, sc + Vec2{ -r, -r * 0.35f }, sc + Vec2{ r, r * 0.35f });
			if (hpRatio < 0.35f)
				Utils::DrawLine(hdc, sc + Vec2{ -r * 0.2f, r }, sc + Vec2{ r * 0.2f, -r });
			::SelectObject(hdc, prev);
			::DeleteObject(crackPen);
		}

		::SelectObject(hdc, oldPen);
		::DeleteObject(rarityPen);
>>>>>>> Stashed changes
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
	m_grid.QueryRect(center.x - pad, center.y - pad, center.x + pad, center.y + pad,
		[&](MineralHandle h)
		{
			if (h == exclude)
				return;
			const MineralEntity* e = m_pool.Get(h);
			if (!e)
				return;
			const float sumR = radius + e->radius;
			if ((e->pos - center).LengthSquared() <= sumR * sumR)
			{
				out.push_back(ToSample(h, *e));
			}
		});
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

	m_grid.QueryRect(minX, minY, maxX, maxY,
		[&](MineralHandle h)
		{
			const MineralEntity* e = m_pool.Get(h);
			if (!e)
				return;
			const Vec2 rel = e->pos - origin;
			const float proj = std::clamp(rel.Dot(unitDir), 0.f, maxDistance);
			const Vec2 closest = origin + unitDir * proj;
			const float maxR = thickness + e->radius;
			if ((e->pos - closest).LengthSquared() <= maxR * maxR)
			{
				out.push_back(ToSample(h, *e));
			}
		});
}

std::optional<MineralSample> MineralField::Nearest(
	Vec2 pos,
	float maxRadius,
	MineralHandle exclude) const
{
	std::optional<MineralSample> best;
	float bestDistSq = FLT_MAX;

	const float pad = maxRadius + m_maxMineralRadius;
	m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad,
		[&](MineralHandle h)
		{
			if (h == exclude)
				return;
			const MineralEntity* e = m_pool.Get(h);
			if (!e)
				return;
			const Vec2 delta = e->pos - pos;
			const float dSq = delta.LengthSquared();
			const float limit = maxRadius + e->radius;
			if (dSq <= limit * limit && dSq < bestDistSq)
			{
				bestDistSq = dSq;
				best = ToSample(h, *e);
			}
		});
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
	m_grid.QueryRect(pos.x - pad, pos.y - pad, pos.x + pad, pos.y + pad,
		[&](MineralHandle h)
		{
			const MineralEntity* e = m_pool.Get(h);
			if (!e)
				return;
			const Vec2 diff = pos - e->pos;
			const float distSq = diff.LengthSquared();
			const float minDist = bodyRadius + e->radius;
			if (distSq < minDist * minDist)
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
		});
	return res;
}

std::optional<Vec2> MineralField::GetCoreWorldPos() const
{
	if (!HasAliveCore())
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
		float yieldBonus = 1.f;
		if (def.currency == Currency::Crystal)
			yieldBonus += std::max(0.f, m_stats.Get(StatId::CrystalYield));
		else if (def.currency == Currency::CoreShard)
			yieldBonus += std::max(0.f, m_stats.Get(StatId::ShardYield));
		const float totalMult = m_stats.Get(StatId::RewardMultiplier) * entity->depthRewardMult * yieldBonus;
		const int64_t reward = Formulas::MineralReward(def.baseReward, totalMult);

		KillEvent ev{};
		ev.handle = target;
		ev.pos = entity->pos;
		ev.type = entity->type;
		ev.currency = def.currency;
		ev.reward = reward;
		ev.damage = dmg;
		ev.source = request.source;
		ev.depth = request.depth;
		ev.isCore = def.isCore;

		const Vec2 removedPos = entity->pos;
		m_brokenIds.insert(entity->persistentId);
		m_grid.Remove(target, removedPos);
		m_pool.Free(target);
		if (target == m_coreHandle)
			m_coreHandle = MineralHandle{};

		result.kill = ev;
	}
	return result;
}

float MineralField::GetCoreHpRemaining() const
{
	if (!m_coreHandle.IsValid())
		return 0.f;
	const MineralEntity* core = m_pool.Get(m_coreHandle);
	return core ? std::max(0.f, core->hp) : 0.f;
}
