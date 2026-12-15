#include "pch.h"
#include "Game/Presentation/ParticleSystem.h"
#include "Game/Data/MineralTable.h"
#include "Game/Data/RarityTable.h"

ParticleSystem::ParticleSystem(Signal<const KillEvent&>& onKill, const ICamera& camera)
	: m_camera(camera)
	, m_rng(std::random_device{}())
{
	SetZOrder(1);
	for (size_t i = 0; i < ToIndex(MineralType::Count); ++i)
	{
		const auto& def = MINERAL_TABLE[i];
		m_brushes[i] = ::CreateSolidBrush(RGB(def.r, def.g, def.b));
	}

	m_killConn = onKill.Connect([this](const KillEvent& ev)
	{
		SpawnBurst(ev);
	});
}

ParticleSystem::~ParticleSystem()
{
	for (HBRUSH b : m_brushes)
	{
		if (b) ::DeleteObject(b);
	}
}

void ParticleSystem::SpawnBurst(const KillEvent& ev)
{
	const RarityDef& rarity = GetRarityDef(GetMineralDef(ev.type).rarity);
	const int count = ev.isCore ? 56 : rarity.particles;
	std::uniform_real_distribution<float> angleDist(0.f, 2.f * PI);
	std::uniform_real_distribution<float> speedDist(38.f, ev.isCore ? 190.f : 125.f);
	std::uniform_real_distribution<float> lifeDist(0.18f, 0.48f);

	const uint8_t typeIdx = static_cast<uint8_t>(ToIndex(ev.type));
	for (int i = 0; i < count; ++i)
	{
		Particle& p = m_pool[m_cursor];
		m_cursor = (m_cursor + 1) % POOL_SIZE;

		p.pos = ev.pos;
		p.vel = Vec2::FromAngle(angleDist(m_rng)) * speedDist(m_rng);
		p.maxLife = lifeDist(m_rng);
		p.life = p.maxLife;
		const float rarityBoost = 1.f + 0.25f * static_cast<float>(ToIndex(GetMineralDef(ev.type).rarity));
		p.size = (ev.isCore ? 3.8f : 2.0f) * rarityBoost;
		p.typeIndex = typeIdx;
		p.alive = true;
	}
}

void ParticleSystem::Update()
{
	const float dt = fDT;
	if (dt <= 0.f)
		return;

	for (auto& p : m_pool)
	{
		if (!p.alive)
			continue;
		p.life -= dt;
		if (p.life <= 0.f)
		{
			p.alive = false;
			continue;
		}
		p.pos += p.vel * dt;
		p.vel *= std::max(0.f, 1.f - 4.5f * dt);
	}
}

void ParticleSystem::Render(HDC hdc)
{
	for (const auto& p : m_pool)
	{
		if (!p.alive || !m_camera.IsVisible(p.pos, 8.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(p.pos);
		const float ratio = p.life / std::max(0.01f, p.maxLife);
		const int half = std::max(1, static_cast<int>(p.size * ratio));
		const int x = static_cast<int>(sc.x);
		const int y = static_cast<int>(sc.y);
		RECT rt{ x - half, y - half, x + half, y + half };
		::FillRect(hdc, &rt, m_brushes[p.typeIndex]);
	}
}
