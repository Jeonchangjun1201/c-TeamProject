#pragma once
#include <cmath>
#include "Object.h"
#include "Game/Common/ICamera.h"

class Backdrop final : public Object
{
public:
	explicit Backdrop(COLORREF bgColor = RGB(16, 19, 28), bool drawGrid = false, const ICamera* camera = nullptr)
		: m_bgBrush(::CreateSolidBrush(bgColor))
		, m_gridPen(drawGrid ? ::CreatePen(PS_SOLID, 1, RGB(26, 32, 46)) : nullptr)
		, m_drawGrid(drawGrid)
		, m_camera(camera)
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

		if (m_drawGrid && m_gridPen)
		{
			HPEN oldPen = (HPEN)::SelectObject(hdc, m_gridPen);
			if (m_camera)
			{
				const Vec2 cam = m_camera->GetPos();
				const float startX = std::fmod(-cam.x + WINDOW_WIDTH * 0.5f, static_cast<float>(TILE));
				const float startY = std::fmod(-cam.y + WINDOW_HEIGHT * 0.5f, static_cast<float>(TILE));
				for (float x = startX - TILE; x < WINDOW_WIDTH + TILE; x += TILE)
					Utils::DrawLine(hdc, { x, 0.f }, { x, (float)WINDOW_HEIGHT });
				for (float y = startY - TILE; y < WINDOW_HEIGHT + TILE; y += TILE)
					Utils::DrawLine(hdc, { 0.f, y }, { (float)WINDOW_WIDTH, y });
			}
			else
			{
				for (int x = TILE; x < WINDOW_WIDTH; x += TILE)
					Utils::DrawLine(hdc, { (float)x, 36.f }, { (float)x, (float)WINDOW_HEIGHT });
				for (int y = 36; y < WINDOW_HEIGHT; y += TILE)
					Utils::DrawLine(hdc, { 0.f, (float)y }, { (float)WINDOW_WIDTH, (float)y });
			}
			::SelectObject(hdc, oldPen);
		}
	}

private:
	HBRUSH m_bgBrush = nullptr;
	HPEN m_gridPen = nullptr;
	bool m_drawGrid = false;
	const ICamera* m_camera = nullptr;
};
