#pragma once
#include <string>
#include "Game/Presentation/UI/UIElement.h"

class UIGauge final : public UIElement
{
public:
	UIGauge(Vec2 pos, Vec2 size, COLORREF fillColor = RGB(90, 210, 145));

	void Render(HDC hdc) override;

	void SetRatio(float ratio) { m_ratio = std::clamp(ratio, 0.f, 1.f); }
	void SetLabel(std::wstring label) { m_label = std::move(label); }
	void SetFillColor(COLORREF color) { m_fillColor = color; }

private:
	float m_ratio = 1.f;
	std::wstring m_label;
	COLORREF m_bgColor = RGB(28, 32, 42);
	COLORREF m_fillColor = RGB(90, 210, 145);
	COLORREF m_borderColor = RGB(120, 135, 160);
};
