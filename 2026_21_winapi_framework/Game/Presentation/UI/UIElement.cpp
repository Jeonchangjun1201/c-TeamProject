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
	const Vec2 pos = GetPos();
	const Vec2 half = GetSize() * 0.5f;
	return point.x >= pos.x - half.x && point.x <= pos.x + half.x
		&& point.y >= pos.y - half.y && point.y <= pos.y + half.y;
}
