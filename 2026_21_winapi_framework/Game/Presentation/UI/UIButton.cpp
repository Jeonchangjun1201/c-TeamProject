#include "pch.h"
#include "Game/Presentation/UI/UIButton.h"

UIButton::UIButton(Vec2 pos, Vec2 size, std::wstring text, std::function<void()> onClick)
	: m_text(std::move(text))
	, m_onClick(std::move(onClick))
{
	SetPos(pos);
	SetSize(size);
}

void UIButton::SetColors(COLORREF normal, COLORREF hover, COLORREF disabled, COLORREF textColor)
{
	m_normalColor = normal;
	m_hoverColor = hover;
	m_disabledColor = disabled;
	m_textColor = textColor;
}

void UIButton::OnClick()
{
	if (m_onClick)
		m_onClick();
}

void UIButton::Render(HDC hdc)
{
	const COLORREF fill = !IsEnabled() ? m_disabledColor : (IsHovered() ? m_hoverColor : m_normalColor);
	const COLORREF border = IsHovered() && IsEnabled() ? RGB(255, 225, 130) : RGB(120, 140, 165);

	HBRUSH brush = ::CreateSolidBrush(fill);
	HPEN pen = ::CreatePen(PS_SOLID, 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);

	Utils::DrawRect(hdc, GetPos(), GetSize());

	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
	::DeleteObject(brush);
	::DeleteObject(pen);

	const COLORREF txt = IsEnabled() ? m_textColor : RGB(120, 125, 135);
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, txt);
}
