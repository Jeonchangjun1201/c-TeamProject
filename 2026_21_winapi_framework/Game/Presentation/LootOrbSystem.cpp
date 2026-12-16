#include "pch.h"
#include "Game/Presentation/LootOrbSystem.h"
#include "Game/Data/MineralTable.h"
#include "Game/Data/RarityTable.h"
#include "Game/Domain/CoreCollection.h"
#include <bit>

LootOrbSystem::LootOrbSystem(
	const FollowCamera& camera,
	std::function<Vec2()> getCollectorPos)
	: m_camera(camera)
	, m_getCollectorPos(std::move(getCollectorPos))
	, m_rng(std::random_device{}())
{
	SetZOrder(0);
}

void LootOrbSystem::SpawnFromKill(const KillEvent& ev)
{
	// Cap only the visual effect. RunLedger credits the full reward on break.
	const auto count = std::min<int64_t>(ev.reward, POOL_SIZE);
	const auto& mineral = GetMineralDef(ev.type);
	COLORREF color = RGB(mineral.r, mineral.g, mineral.b);
	if (ev.coreBit & CoreCollection::All)
	{
		const auto& grade = RARITY_TABLE[std::countr_zero(ev.coreBit) / CoreCollection::Names.size()];
		color = RGB(grade.r, grade.g, grade.b);
	}
	std::uniform_real_distribution<float> angDist(0.f, 2.f * PI);
	std::uniform_real_distribution<float> spdDist(0.f, 140.f);

	for (int i = 0; i < count; ++i)
	{
		Orb& o = m_pool[m_cursor];
		m_cursor = (m_cursor + 1) % POOL_SIZE;
		o.pos = ev.pos;
		o.vel = Vec2::FromAngle(angDist(m_rng)) * spdDist(m_rng);
		o.age = 0.f;
		o.color = color;
		o.alive = true;
	}
}

void LootOrbSystem::Update()
{
	const float dt = fDT;
	if (dt <= 0.f || !m_getCollectorPos)
		return;

	const Vec2 target = m_getCollectorPos();
	for (auto& o : m_pool)
	{
		if (!o.alive)
			continue;
		constexpr float scatterDuration = 0.30f;
		constexpr float pullStart = 0.35f;
		constexpr float collectRadius = 8.f;
		if (o.age < scatterDuration)
			o.pos += o.vel * dt;
		o.age += dt;
		if (o.age < pullStart)
			continue;

		const Vec2 toPlayer = target - o.pos;
		const float distance = toPlayer.Length();
		if (distance > collectRadius)
		{
			const float pullTime = o.age - pullStart;
			const float pullSpeed = std::min(150.f + pullTime * 900.f, 600.f);
			const float step = std::min(pullSpeed * dt, distance);
			o.pos += (toPlayer / distance) * step;
		}
		if ((target - o.pos).LengthSquared() <= collectRadius * collectRadius)
			o.alive = false;
	}
}

void LootOrbSystem::Render(HDC hdc)
{
	const auto previous = ::GetDCBrushColor(hdc);
	for (const auto& o : m_pool)
	{
		if (!o.alive || !m_camera.IsVisible(o.pos, 8.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(o.pos);
		const int x = static_cast<int>(sc.x);
		const int y = static_cast<int>(sc.y);
		RECT rt{ x - 2, y - 2, x + 3, y + 3 };
		::SetDCBrushColor(hdc, o.color);
		::FillRect(hdc, &rt, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
	}
	::SetDCBrushColor(hdc, previous);
}
