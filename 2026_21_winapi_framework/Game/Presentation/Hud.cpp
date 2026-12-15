#include "pch.h"
#include "Game/Presentation/Hud.h"
#include <format>

Hud::Hud(const FuelTank& fuel)
	: m_fuel(fuel)
	, m_gaugeBgBrush(::CreateSolidBrush(RGB(32, 40, 52)))
	, m_gaugeFgBrush(::CreateSolidBrush(RGB(36, 126, 109)))
	, m_gaugeLowBrush(::CreateSolidBrush(RGB(161, 57, 62)))
{
}

Hud::~Hud()
{
	if (m_gaugeBgBrush) ::DeleteObject(m_gaugeBgBrush);
	if (m_gaugeFgBrush) ::DeleteObject(m_gaugeFgBrush);
	if (m_gaugeLowBrush) ::DeleteObject(m_gaugeLowBrush);
}

void Hud::Render(HDC hdc)
{
	const float fuelRatio = m_fuel.GetRatio();
	const Vec2 gaugeCenter{ WINDOW_WIDTH * 0.5f, 17.f };
	const Vec2 gaugeSize{ 160.f, 16.f };
	const RECT bg = Utils::MakeRect(gaugeCenter, gaugeSize);
	::FillRect(hdc, &bg, m_gaugeBgBrush);

	const int fillWidth = static_cast<int>((bg.right - bg.left - 2) * fuelRatio);
	if (fillWidth > 0)
	{
		const float width = static_cast<float>(fillWidth);
		const Vec2 fillCenter{ bg.left + 1.f + width * 0.5f, gaugeCenter.y };
		const RECT fg = Utils::MakeRect(fillCenter, { width, gaugeSize.y - 2.f });
		const HBRUSH brush = fuelRatio < 0.25f ? m_gaugeLowBrush : m_gaugeFgBrush;
		::FillRect(hdc, &fg, brush);
	}

	const auto text = std::format(L"FUEL {:.1f}s", m_fuel.GetRemaining());
	Utils::DrawTextColorBox(hdc, gaugeCenter, gaugeSize, text, RGB(245, 248, 255));
}
