#pragma once
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Data/DepthTable.h"

class Backdrop final : public Object
{
public:
	// drawDepthRings + camera 를 주면 DEPTH_BANDS 거리로 동심원 계층을 그린다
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
		::FillRect(hdc, &full, m_bgBrush);

		if (!m_drawDepthRings || m_camera == nullptr)
			return;

		// 지금 카메라가 있는 존 이름. 같은 이름의 링만 더 진하게 그린다
		const float depth = m_camera->GetPos().Length();
		const wchar_t* zone = GetDepthZoneName(depth);

		// 채우기 없는 원은 프레임워크 GDISelector(Hollow) 사용
		GDISelector hollow(hdc, BrushType::Hollow);
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_ringPen);

		for (const DepthBand& band : DEPTH_BANDS)
		{
			if (band.distance <= 1.f)
				continue;

			const bool currentZone = (band.zoneName == zone);
			::SelectObject(hdc, currentZone ? m_ringHotPen : m_ringPen);

			// 월드 원점 (0,0) 기준 원을 스크린 좌표로 변환. 반지름 = 계층 거리
			const Vec2 screen = m_camera->WorldToScreen({ 0.f, 0.f });
			const float diameter = band.distance * 2.f;
			Utils::DrawEllipse(hdc, screen, { diameter, diameter });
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
