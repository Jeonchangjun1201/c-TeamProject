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

	// 누른 순간이 아니라, 뗄 때도 여전히 안쪽이면 클릭으로 처리한다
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
	const RECT rt = Utils::MakeRect(GetPos(), GetSize()); // 렉트 계산을 통해서 현재 감지 범위를 구함
	const POINT pt{ static_cast<LONG>(point.x), static_cast<LONG>(point.y) }; // 현재 커서의 위치를 구함
	return ::PtInRect(&rt, pt) != FALSE; // 커서가 렉트 내부에 있는지에 대한 결과값을 반환함(PtInRect는 BOOL(int)을 반환해서 해당값을 int로 치환하기 위해서 != FALSE 를 활용함)
}
