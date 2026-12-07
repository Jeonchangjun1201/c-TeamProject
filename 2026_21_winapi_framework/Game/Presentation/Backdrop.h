#pragma once
#include "Object.h"

class Backdrop final : public Object
{
public:
	explicit Backdrop(COLORREF bgColor = RGB(16, 19, 28), bool drawGrid = false)
		: m_bgBrush(::CreateSolidBrush(bgColor))
		, m_gridPen(drawGrid ? ::CreatePen(PS_SOLID, 1, RGB(26, 32, 46)) : nullptr)
		, m_drawGrid(drawGrid)
	{
	}

	~Backdrop() override
	{
		if (m_bgBrush) ::DeleteObject(m_bgBrush);
		if (m_gridPen) ::DeleteObject(m_gridPen);
	}

	void Render(HDC hdc) override
	{
		RECT full{ 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
		::FillRect(hdc, &full, m_bgBrush);
	}

private:
	HBRUSH m_bgBrush = nullptr;
	HPEN m_gridPen = nullptr;
	bool m_drawGrid = false;
};
