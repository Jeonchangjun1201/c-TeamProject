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

	e.pos = ev.pos + Vec2{ 0.f, -10.f };
	e.life = 0.55f;
	const int rounded = std::max(1, static_cast<int>(std::lround(ev.damage)));
	e.big = ev.isCrit || ev.damage >= BIG_DAMAGE_THRESHOLD;
	e.scale = e.big ? 1.65f : 1.f;
	e.text = ev.isCrit ? std::format(L"{}!", rounded) : std::to_wstring(rounded);

	if (ev.isCrit || e.big)
		e.color = RGB(255, 200, 60);
	else if (ev.source == HitSource::Chain)
		e.color = RGB(120, 230, 255);
	else if (ev.source == HitSource::Resonance)
		e.color = RGB(245, 130, 255);
	else if (ev.source == HitSource::Orbit)
		e.color = RGB(255, 220, 120);
	else if (ev.source == HitSource::Serpent)
		e.color = RGB(120, 255, 180);
	else if (ev.source == HitSource::Area)
		e.color = RGB(255, 160, 100);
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
		e.pos.y -= (e.big ? 38.f : 26.f) * dt;
		if (e.big && e.life > 0.35f)
			e.scale = std::min(2.1f, e.scale + 2.5f * dt);
	}
}

void DamageTextSystem::Render(HDC hdc)
{
	::SetBkMode(hdc, TRANSPARENT);
	for (const auto& e : m_pool)
	{
		if (!e.alive || !m_camera.IsVisible(e.pos, 40.f))
			continue;

		const Vec2 sc = m_camera.WorldToScreen(e.pos);
		const int x = static_cast<int>(sc.x);
		const int y = static_cast<int>(sc.y);

		if (e.big)
		{
			// 메이플식: 그림자 + 본문 오프셋으로 크게 보이게
			::SetTextColor(hdc, RGB(40, 20, 0));
			for (int ox = -1; ox <= 1; ++ox)
				for (int oy = -1; oy <= 1; ++oy)
					if (ox || oy)
						::TextOutW(hdc, x + ox, y + oy - 2, e.text.c_str(), static_cast<int>(e.text.length()));
			::SetTextColor(hdc, e.color);
			::TextOutW(hdc, x, y - 2, e.text.c_str(), static_cast<int>(e.text.length()));
			::TextOutW(hdc, x + 1, y - 3, e.text.c_str(), static_cast<int>(e.text.length()));
		}
		else
		{
			::SetTextColor(hdc, e.color);
			::TextOutW(hdc, x, y, e.text.c_str(), static_cast<int>(e.text.length()));
		}
	}
}
