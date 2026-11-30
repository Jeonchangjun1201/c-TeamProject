#include "pch.h"
#include "Game/Presentation/UI/UILabel.h"

UILabel::UILabel(Vec2 pos, Vec2 size, std::wstring text, COLORREF color, UINT format)
	: m_text(std::move(text))
	, m_color(color)
	, m_format(format)
{
	SetPos(pos);
	SetSize(size);
}

void UILabel::Render(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, m_color, m_format);
}
