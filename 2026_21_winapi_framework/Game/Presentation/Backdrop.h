#pragma once
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Data/DepthTable.h"

class Backdrop final : public Object
{
public:
	// drawDepthRings=true 이고 camera 있으면 DEPTH_BANDS 거리로 링을 그림
	explicit Backdrop(
		COLORREF bgColor = RGB(16, 19, 28),
		bool drawDepthRings = false,
		const ICamera* camera = nullptr)
		: m_bgBrush(::CreateSolidBrush(bgColor))
		, m_ringPen(::CreatePen(PS_SOLID, 1, RGB(38, 52, 74)))
		, m_ringHotPen(::CreatePen(PS_SOLID, 2, RGB(70, 105, 145)))
		, m_drawDepthRings(drawDepthRings)
		, m_camera(camera)
	{
		SetZOrder(-10);
	}

	~Backdrop() override
	{
		if (m_bgBrush) ::DeleteObject(m_bgBrush);
		if (m_ringPen) ::DeleteObject(m_ringPen);
		if (m_ringHotPen) ::DeleteObject(m_ringHotPen);
	}

	void Render(HDC hdc) override
	{
		RECT full{ 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
		::FillRect(hdc, &full, m_bgBrush); // 배경 먼저

		if (!m_drawDepthRings || !m_camera)
			return; // Hangar처럼 링 안 쓰는 씬

		// 지금 카메라(플레이어)가 있는 존 이름
		const wchar_t* zone = GetDepthZoneName(m_camera->GetPos().Length());
		GDISelector hollow(hdc, BrushType::Hollow); // 채우기 없이 테두리만
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_ringPen);

		for (const DepthBand& band : DEPTH_BANDS)
		{
			if (band.distance <= 1.f)
				continue; // Surface(0)는 점 수준이라 스킵

			// 현재 존이면 진한 펜, 아니면 연한 펜
			::SelectObject(hdc, band.zoneName == zone ? m_ringHotPen : m_ringPen);

			// 월드 원점 기준 원. 반지름 = 그 계층 시작 거리
			const Vec2 screen = m_camera->WorldToScreen({ 0.f, 0.f });
			Utils::DrawEllipse(hdc, screen, { band.distance * 2.f, band.distance * 2.f });
		}
		::SelectObject(hdc, oldPen);
	}

private:
	HBRUSH m_bgBrush = nullptr;
	HPEN m_ringPen = nullptr;
	HPEN m_ringHotPen = nullptr;
	bool m_drawDepthRings = false;
	const ICamera* m_camera = nullptr;
};
