#pragma once
#include <algorithm>
#include <cmath>
#include "Object.h"
#include "Game/World/FollowCamera.h"

class Backdrop final : public Object
{
public:
	explicit Backdrop(COLORREF bgColor = RGB(16, 19, 28), bool drawGrid = false, const FollowCamera* camera = nullptr)
		: m_bgColor(bgColor)
		, m_bgBrush(::CreateSolidBrush(bgColor))
		, m_gridPen(drawGrid ? ::CreatePen(PS_SOLID, 1, RGB(26, 32, 46)) : nullptr)
		, m_ringPen(camera ? ::CreatePen(PS_DASH, 1, RGB(58, 72, 98)) : nullptr)
		, m_originPen(camera ? ::CreatePen(PS_SOLID, 1, RGB(70, 155, 140)) : nullptr)
		, m_drawGrid(drawGrid)
		, m_camera(camera)
	{
	}

	~Backdrop() override
	{
		if (m_bgBrush) ::DeleteObject(m_bgBrush);
		if (m_gridPen) ::DeleteObject(m_gridPen);
		if (m_ringPen) ::DeleteObject(m_ringPen);
		if (m_originPen) ::DeleteObject(m_originPen);
	}

	void Render(HDC hdc) override
	{
		RECT full{ 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
		if (m_camera)
		{
			// Shift ambient tint deeper/warmer as camera descends farther from origin
			const float depthT = std::clamp(m_camera->GetPos().Length() / 1400.f, 0.f, 1.f);
			const int r = static_cast<int>(14 + depthT * 26.f);
			const int g = static_cast<int>(18 - depthT * 7.f);
			const int b = static_cast<int>(28 - depthT * 12.f);
			HBRUSH depthBrush = ::CreateSolidBrush(RGB(r, g, b));
			::FillRect(hdc, &full, depthBrush);
			::DeleteObject(depthBrush);
		}
		else
		{
			::FillRect(hdc, &full, m_bgBrush);
		}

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

		// Concentric planetary stratum rings centered at (0, 0)
		if (m_camera && m_ringPen && m_originPen)
		{
			const Vec2 originSc = m_camera->WorldToScreen({ 0.f, 0.f });
			HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));

			// Drop zone safe circle
			HPEN oldPen = (HPEN)::SelectObject(hdc, m_originPen);
			if (m_camera->IsVisible({ 0.f, 0.f }, 100.f))
			{
				Utils::DrawEllipse(hdc, originSc, { 148.f, 148.f });
				Utils::DrawTextColorBox(hdc, { originSc.x, originSc.y - 62.f }, { 120.f, 14.f },
					L"DROP ZONE", RGB(95, 185, 165));
			}

			// Stratum rings
			::SelectObject(hdc, m_ringPen);
			constexpr float RINGS[] = { 260.f, 540.f, 860.f, 1220.f, 1520.f };
			const float camDist = m_camera->GetPos().Length();
			for (float radius : RINGS)
			{
				if (std::fabs(camDist - radius) < 460.f)
				{
					Utils::DrawEllipse(hdc, originSc, { radius * 2.f, radius * 2.f });
				}
			}

			::SelectObject(hdc, oldPen);
			::SelectObject(hdc, oldBrush);
		}
	}

private:
	COLORREF m_bgColor = RGB(16, 19, 28);
	HBRUSH m_bgBrush = nullptr;
	HPEN m_gridPen = nullptr;
	HPEN m_ringPen = nullptr;
	HPEN m_originPen = nullptr;
	bool m_drawGrid = false;
	const FollowCamera* m_camera = nullptr;
};
