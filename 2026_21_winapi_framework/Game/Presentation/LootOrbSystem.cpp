#include "pch.h"
#include "Game/Presentation/LootOrbSystem.h"
#include "Game/Data/MineralTable.h"
#include "Game/Data/RarityTable.h"

LootOrbSystem::LootOrbSystem(
	Signal<const KillEvent&>& onKill,
	const ICamera& camera,
	std::function<Vec2()> getCollectorPos)
	: m_camera(camera)
	, m_getCollectorPos(std::move(getCollectorPos))
	, m_rng(std::random_device{}())
{
	SetZOrder(0);
	m_brushes[ToIndex(Currency::Ore)] = ::CreateSolidBrush(RGB(255, 205, 95));
	m_brushes[ToIndex(Currency::Crystal)] = ::CreateSolidBrush(RGB(105, 235, 255));
	m_brushes[ToIndex(Currency::CoreShard)] = ::CreateSolidBrush(RGB(255, 110, 100));

	m_killConn = onKill.Connect([this](const KillEvent& ev)
	{
		SpawnFromKill(ev);
	});
}

LootOrbSystem::~LootOrbSystem()
{
	for (HBRUSH b : m_brushes)
	{
		if (b) ::DeleteObject(b);
	}
}

void LootOrbSystem::SpawnFromKill(const KillEvent& ev)
{
	const int count = ev.isCore ? 18 : GetRarityDef(GetMineralDef(ev.type).rarity).lootOrbs;
	std::uniform_real_distribution<float> angDist(0.f, 2.f * PI);
	std::uniform_real_distribution<float> spdDist(55.f, 130.f);
	const uint8_t curIdx = static_cast<uint8_t>(ToIndex(ev.currency));

	for (int i = 0; i < count; ++i)
	{
		Orb& o = m_pool[m_cursor];
		m_cursor = (m_cursor + 1) % POOL_SIZE;
		o.pos = ev.pos;
		o.vel = Vec2::FromAngle(angDist(m_rng)) * spdDist(m_rng);
		o.age = 0.f;
		o.currencyIdx = curIdx;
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
		o.age += dt;
		if (o.age > 4.5f)
		{
			o.alive = false;
			continue;
		}

		if (o.age < 0.16f)
		{
			o.pos += o.vel * dt;
			o.vel *= std::max(0.f, 1.f - 5.f * dt);
		}
		else
		{
			const Vec2 toTarget = target - o.pos;
			const float distSq = toTarget.LengthSquared();
			if (distSq < 12.f * 12.f)
			{
				o.alive = false;
				continue;
			}
			const float pullSpeed = 240.f + o.age * 380.f;
			o.pos += toTarget.Normalized() * (pullSpeed * dt);
		}
	}
}

void LootOrbSystem::Render(HDC hdc)
{
	for (const auto& o : m_pool)
	{
		if (!o.alive || !m_camera.IsVisible(o.pos, 8.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(o.pos);
		const int x = static_cast<int>(sc.x);
		const int y = static_cast<int>(sc.y);
		RECT rt{ x - 2, y - 2, x + 3, y + 3 };
		::FillRect(hdc, &rt, m_brushes[o.currencyIdx]);
	}
}
