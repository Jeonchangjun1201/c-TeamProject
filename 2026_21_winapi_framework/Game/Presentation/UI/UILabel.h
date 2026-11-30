#pragma once
#include <string>
#include "Game/Presentation/UI/UIElement.h"

class UILabel final : public UIElement
{
public:
	UILabel(Vec2 pos, Vec2 size, std::wstring text, COLORREF color = RGB(230, 235, 245),
		UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	void Render(HDC hdc) override;
	void SetText(std::wstring text) { m_text = std::move(text); }
	void SetColor(COLORREF color) { m_color = color; }

private:
	std::wstring m_text;
	COLORREF m_color;
	UINT m_format;
};
