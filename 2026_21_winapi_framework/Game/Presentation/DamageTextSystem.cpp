#include "pch.h"
#include "Game/Presentation/DamageTextSystem.h"

DamageTextSystem::DamageTextSystem(Signal<const DamageEvent&>& onDamage, const ICamera& camera)
	: m_camera(camera)
{
	SetZOrder(2);
	m_dmgConn = onDamage.Connect([this](const DamageEvent& ev)
	{
		Spawn(ev);
	});
}

void DamageTextSystem::Spawn(const DamageEvent& ev)
{
	Entry& e = m_pool[m_cursor];
	m_cursor = (m_cursor + 1) % POOL_SIZE;

	e.pos = ev.pos + Vec2{ 0.f, -8.f };
	e.life = 0.42f;
	const int rounded = std::max(1, static_cast<int>(std::lround(ev.damage)));
	e.text = ev.isCrit ? std::format(L"{}!", rounded) : std::to_wstring(rounded);
	if (ev.isCrit)
		e.color = RGB(255, 230, 90);
	else if (ev.source == HitSource::Chain)
		e.color = RGB(120, 230, 255);
	else if (ev.source == HitSource::Resonance)
		e.color = RGB(245, 130, 255);
	else if (ev.source == HitSource::Orbit)
		e.color = RGB(140, 210, 255);
	else if (ev.source == HitSource::Flame)
		e.color = RGB(255, 150, 70);
	else if (ev.source == HitSource::Boomerang)
		e.color = RGB(255, 210, 90);
	else if (ev.source == HitSource::Rocket)
		e.color = RGB(255, 110, 90);
	else if (ev.source == HitSource::Mine)
		e.color = RGB(120, 255, 150);
	else if (ev.source == HitSource::Laser)
		e.color = RGB(180, 255, 220);
	else if (ev.source == HitSource::Drone)
		e.color = RGB(255, 195, 90);
	else if (ev.source == HitSource::Area)
		e.color = RGB(255, 170, 120);
	else
		e.color = RGB(235, 240, 248);
	e.alive = true;
}

void DamageTextSystem::Update()
{
	const float dt = fDT;
	if (dt <= 0.f)
		return;
	for (auto& e : m_pool)
	{
		if (!e.alive)
			continue;
		e.life -= dt;
		if (e.life <= 0.f)
		{
			e.alive = false;
			continue;
		}
		e.pos.y -= 26.f * dt;
	}
}

void DamageTextSystem::Render(HDC hdc)
{
	::SetBkMode(hdc, TRANSPARENT);
	for (const auto& e : m_pool)
	{
		if (!e.alive || !m_camera.IsVisible(e.pos, 24.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(e.pos);
		::SetTextColor(hdc, e.color);
		::TextOutW(hdc, static_cast<int>(sc.x), static_cast<int>(sc.y),
			e.text.c_str(), static_cast<int>(e.text.length()));
	}
}
