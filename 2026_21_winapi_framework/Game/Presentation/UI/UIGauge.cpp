#include "pch.h"
#include "Game/Presentation/UI/UIGauge.h"

UIGauge::UIGauge(Vec2 pos, Vec2 size, COLORREF fillColor)
	: m_fillColor(fillColor)
{
	SetPos(pos);
	SetSize(size);
}

void UIGauge::Render(HDC hdc)
{
	const RECT rt = Utils::MakeRect(GetPos(), GetSize());
	HBRUSH bg = ::CreateSolidBrush(m_bgColor);
	HBRUSH fg = ::CreateSolidBrush(m_fillColor);
	HPEN border = ::CreatePen(PS_SOLID, 1, m_borderColor);

	::FillRect(hdc, &rt, bg);
	const int fillW = static_cast<int>((rt.right - rt.left - 2) * m_ratio);
	if (fillW > 0)
	{
		RECT fillRt{ rt.left + 1, rt.top + 1, rt.left + 1 + fillW, rt.bottom - 1 };
		::FillRect(hdc, &fillRt, fg);
	}

	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
	HPEN oldPen = (HPEN)::SelectObject(hdc, border);
	::Rectangle(hdc, rt.left, rt.top, rt.right, rt.bottom);
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);

	::DeleteObject(bg);
	::DeleteObject(fg);
	::DeleteObject(border);

	if (!m_label.empty())
	{
		Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_label, RGB(245, 248, 255));
	}
}
