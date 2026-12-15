#include "pch.h"
#include "Game/Presentation/UI/UIElement.h"

void UIElement::Update()
{
	if (!m_enabled)
	{
		m_hovered = false;
		m_pressed = false;
		return;
	}

	const Vec2 mouse = Input::GetMousePos();
	m_hovered = HitTest(mouse);

	// 누른 순간뿐이 아니라, 뗄 때도 여전히 안쪽이여야만 클릭으로 처리함
	if (m_hovered && GET_KEYDOWN(Key::LBUTTON))
	{
		m_pressed = true;
	}
	else if (GET_KEYUP(Key::LBUTTON))
	{
		if (m_pressed && m_hovered)
		{
			OnClick();
		}
		m_pressed = false;
	}
	else if (!GET_KEY(Key::LBUTTON))
	{
		m_pressed = false;
	}
}

bool UIElement::HitTest(Vec2 point) const
{
	const RECT rt = Utils::MakeRect(GetPos(), GetSize());
	const POINT pt{ static_cast<LONG>(point.x), static_cast<LONG>(point.y) };
	return ::PtInRect(&rt, pt) != FALSE;
}
