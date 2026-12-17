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
	const auto& mineral = GetMineralDef(ev.type);
	COLORREF color = RGB(mineral.r, mineral.g, mineral.b);
	if (ev.coreBit & CoreCollection::All)
	{
		const auto& grade = RARITY_TABLE[std::countr_zero(ev.coreBit) / CoreCollection::Names.size()];
		color = RGB(grade.r, grade.g, grade.b);
	}
	std::uniform_real_distribution<float> angDist(0.f, 2.f * PI);
	std::uniform_real_distribution<float> spdDist(0.f, 140.f);

	for (int64_t i = 0; i < ev.reward; ++i)
	{
		const Vec2 velocity = Vec2::FromAngle(angDist(m_rng)) * spdDist(m_rng);
		m_orbs.push_back({ ev.pos, velocity, 0.f, color });
	}
}

void LootOrbSystem::Update()
{
	const float dt = fDT;
	if (dt <= 0.f || !m_getCollectorPos)
		return;

	constexpr float scatterDuration = 0.30f;
	constexpr float pullStart = 0.35f;
	constexpr float collectRadius = 8.f;
	const Vec2 target = m_getCollectorPos();
	for (auto& o : m_orbs)
	{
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
	}
	std::erase_if(m_orbs, [target](const Orb& orb)
	{
		return orb.age >= pullStart
			&& (target - orb.pos).LengthSquared() <= collectRadius * collectRadius;
	});
}

void LootOrbSystem::Render(HDC hdc)
{
	const auto previous = ::GetDCBrushColor(hdc);
	for (const auto& o : m_orbs)
	{
		if (!m_camera.IsVisible(o.pos, 8.f))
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
