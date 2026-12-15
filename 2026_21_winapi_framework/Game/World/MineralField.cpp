#include "pch.h"
#include "Game/World/MineralField.h"
#include "Game/Data/DepthTable.h"
#include "Game/Data/MineralTable.h"
#include <random>

MineralField::MineralField(const IStatReader& stats, const ICamera& camera)
	: m_stats(stats)
	, m_camera(camera)
	, m_grid(40.f)
{
	// 광물 종류별 색 브러시 준비
	for (size_t i = 0; i < ToIndex(MineralType::Count); ++i)
	{
		const auto& def = MINERAL_TABLE[i];
		m_brushes[i] = ::CreateSolidBrush(RGB(def.r, def.g, def.b));
		m_maxMineralRadius = std::max(m_maxMineralRadius, def.radius);
	}
	m_outlinePen = ::CreatePen(PS_SOLID, 1, RGB(22, 24, 34));

	PlaceCore(); // Core 1개 고정 매장

	// 원점 주변 청크만 한 번 생성 (움직일 때마다 추가 생성 안 함)
	for (int32_t y = -kGenRadius; y <= kGenRadius; ++y)
		for (int32_t x = -kGenRadius; x <= kGenRadius; ++x)
			EnsureChunk(x, y);
}

MineralField::~MineralField()
{
	for (HBRUSH b : m_brushes)
		if (b) ::DeleteObject(b);
	if (m_outlinePen) ::DeleteObject(m_outlinePen);
}

// 청크 좌표를 키 하나로 묶음 (중복 생성 방지용)
uint64_t MineralField::PackChunk(int32_t cx, int32_t cy)
{
	return (static_cast<uint64_t>(static_cast<uint32_t>(cx)) << 32)
		| static_cast<uint64_t>(static_cast<uint32_t>(cy));
}

// 확률 테이블이 아니라 고정 거리에 Core 하나만 둠
void MineralField::PlaceCore()
{
	m_corePos = Vec2::FromAngle(DegToRad(-35.f)) * CORE_BURIAL_DISTANCE;
	m_coreHandle = AddMineral(m_corePos, MineralType::Core);
	m_coreAlive = m_coreHandle.IsValid();
}

// 풀에 광물 하나 넣고 HP·타입 설정
MineralHandle MineralField::AddMineral(Vec2 pos, MineralType type)
{
	MineralEntity* e = nullptr;
	const MineralHandle h = m_pool.Alloc(e);
	if (!h.IsValid())
		return {};

	const MineralDef& def = GetMineralDef(type);
	const float dist = pos.Length(); // 원점에서의 거리 = 계층 판단용
	e->pos = pos;
	e->radius = def.radius;
	// Core는 고정 HP, 일반은 기본 * 종류배수 * 깊이배수
	e->maxHp = def.isCore
		? CORE_BURIAL_HP
		: 15.f * def.hpMultiplier * GetDepthHpMultiplier(dist);
	e->hp = e->maxHp;
	e->type = type;
	m_grid.Insert(h, pos);
	return h;
}

// 청크 한 칸: 랜덤 위치에 광물 심고, 종류는 거리 계층 가중치로 뽑음
void MineralField::EnsureChunk(int32_t cx, int32_t cy)
{
	const uint64_t key = PackChunk(cx, cy);
	if (!m_generatedChunks.insert(key).second)
		return; // 이미 만든 칸이면 스킵
	if (m_pool.AliveCount() + 8 >= MineralPool::CAPACITY)
		return; // 풀 꽉 차면 스킵

	std::mt19937 rng{ std::random_device{}() };
	std::uniform_real_distribution<float> u01(0.f, 1.f);   // 종류 룰렛용 0~1
	std::uniform_real_distribution<float> uOff(0.12f, 0.88f); // 칸 안 위치 오프셋
	const int count = 2 + static_cast<int>(rng() % 3); // 0,1,2 중 하나 -> 한 칸에 2~4개

	for (int i = 0; i < count; ++i)
	{
		const Vec2 pos{
			(static_cast<float>(cx) + uOff(rng)) * kChunkSize,
			(static_cast<float>(cy) + uOff(rng)) * kChunkSize,
		};
		if (pos.LengthSquared() < 70.f * 70.f)
			continue; // 시작 지점 근처는 비움
		if ((pos - m_corePos).LengthSquared() < 90.f * 90.f)
			continue; // Core 바로 위에는 안 올림

		// 원점 거리로 계층 고르고 -> 그 가중치로 종류 결정 -> 생성
		AddMineral(pos, RollMineralAtDistance(pos.Length(), u01(rng)));
	}
}

void MineralField::Render(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_outlinePen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brushes[0]);

	m_pool.ForEachAlive([&](MineralHandle, const MineralEntity& e)
	{
		if (!m_camera.IsVisible(e.pos, e.radius + 16.f))
			return; // 화면 밖이면 안 그림

		const Vec2 sc = m_camera.WorldToScreen(e.pos); // 월드 -> 스크린
		::SelectObject(hdc, m_brushes[ToIndex(e.type)]); // 종류별 색
		Utils::DrawEllipse(hdc, sc, { e.radius * 2.f, e.radius * 2.f }); // 중심+지름으로 원
	});

	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
