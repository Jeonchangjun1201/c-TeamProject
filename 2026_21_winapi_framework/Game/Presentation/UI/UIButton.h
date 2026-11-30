#pragma once
#include <functional>
#include <string>
#include "Game/Presentation/UI/UIElement.h"

class UIButton final : public UIElement
{
public:
	UIButton(Vec2 pos, Vec2 size, std::wstring text, std::function<void()> onClick);

	void Render(HDC hdc) override;

	void SetText(std::wstring text) { m_text = std::move(text); }
	void SetColors(COLORREF normal, COLORREF hover, COLORREF disabled, COLORREF textColor = RGB(240, 245, 255));

protected:
	void OnClick() override;

private:
	std::wstring m_text;
	std::function<void()> m_onClick;
	COLORREF m_normalColor = RGB(45, 62, 86);
	COLORREF m_hoverColor = RGB(68, 98, 134);
	COLORREF m_disabledColor = RGB(36, 38, 44);
	COLORREF m_textColor = RGB(240, 245, 255);
};
