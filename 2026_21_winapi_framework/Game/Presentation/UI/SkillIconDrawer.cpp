#include "pch.h"
#include "Game/Presentation/UI/SkillIconDrawer.h"

namespace SkillIconDrawer
{
	void Draw(HDC hdc, SkillIcon icon, Vec2 c, float s, COLORREF color)
	{
		HPEN pen = ::CreatePen(PS_SOLID, 2, color);
		HBRUSH brush = ::CreateSolidBrush(color);
		HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));

		const auto pt = [&](float dx, float dy) -> POINT
		{
			return POINT{ static_cast<LONG>(c.x + dx * s), static_cast<LONG>(c.y + dy * s) };
		};

		switch (icon)
		{
		case SkillIcon::DrillHead:
		{
			POINT tri[3] = { pt(6.5f, 0.f), pt(-4.5f, -5.f), pt(-4.5f, 5.f) };
			::Polygon(hdc, tri, 3);
			Utils::DrawLine(hdc, { c.x - 1.5f * s, c.y - 3.5f * s }, { c.x - 1.5f * s, c.y + 3.5f * s });
			break;
		}
		case SkillIcon::Chevrons:
		{
			Utils::DrawLine(hdc, { c.x - 5.f * s, c.y - 4.5f * s }, { c.x - 0.5f * s, c.y });
			Utils::DrawLine(hdc, { c.x - 0.5f * s, c.y }, { c.x - 5.f * s, c.y + 4.5f * s });
			Utils::DrawLine(hdc, { c.x + 0.5f * s, c.y - 4.5f * s }, { c.x + 5.f * s, c.y });
			Utils::DrawLine(hdc, { c.x + 5.f * s, c.y }, { c.x + 0.5f * s, c.y + 4.5f * s });
			break;
		}
		case SkillIcon::Thruster:
		{
			POINT wing[3] = { pt(6.f, 0.f), pt(-3.f, -5.f), pt(-1.f, 0.f) };
			::Polyline(hdc, wing, 3);
			POINT wing2[3] = { pt(6.f, 0.f), pt(-3.f, 5.f), pt(-1.f, 0.f) };
			::Polyline(hdc, wing2, 3);
			Utils::DrawLine(hdc, { c.x - 6.5f * s, c.y }, { c.x - 2.f * s, c.y });
			break;
		}
		case SkillIcon::FuelCell:
		{
			Utils::DrawRect(hdc, c, { 8.f * s, 11.f * s });
			Utils::DrawLine(hdc, { c.x - 3.f * s, c.y - 1.5f * s }, { c.x + 3.f * s, c.y - 1.5f * s });
			Utils::DrawLine(hdc, { c.x - 3.f * s, c.y + 2.f * s }, { c.x + 3.f * s, c.y + 2.f * s });
			break;
		}
		case SkillIcon::Shockwave:
		{
			Utils::DrawEllipse(hdc, c, { 12.f * s, 12.f * s });
			Utils::DrawEllipse(hdc, c, { 5.f * s, 5.f * s });
			break;
		}
		case SkillIcon::Bolt:
		{
			POINT bolt[4] = { pt(1.5f, -6.5f), pt(-3.5f, 0.5f), pt(1.5f, 0.5f), pt(-2.f, 6.5f) };
			::Polyline(hdc, bolt, 4);
			break;
		}
		case SkillIcon::Diamond:
		{
			POINT dia[4] = { pt(0.f, -6.5f), pt(6.f, 0.f), pt(0.f, 6.5f), pt(-6.f, 0.f) };
			::Polygon(hdc, dia, 4);
			Utils::DrawEllipse(hdc, c, { 4.f * s, 4.f * s });
			break;
		}
		case SkillIcon::Laser:
		{
			Utils::DrawLine(hdc, { c.x - 6.f * s, c.y + 5.f * s }, { c.x + 6.f * s, c.y - 5.f * s });
			Utils::DrawEllipse(hdc, { c.x + 4.f * s, c.y - 3.5f * s }, { 4.f * s, 4.f * s });
			break;
		}
		case SkillIcon::Nova:
		{
			Utils::DrawEllipse(hdc, c, { 12.5f * s, 12.5f * s });
			POINT bolt[4] = { pt(1.f, -4.5f), pt(-2.5f, 0.f), pt(1.5f, 0.f), pt(-1.f, 4.5f) };
			::Polyline(hdc, bolt, 4);
			break;
		}
		case SkillIcon::DroneFrame:
		{
			Utils::DrawRect(hdc, c, { 7.f * s, 7.f * s });
			Utils::DrawLine(hdc, { c.x - 6.f * s, c.y - 6.f * s }, { c.x - 3.f * s, c.y - 3.f * s });
			Utils::DrawLine(hdc, { c.x + 6.f * s, c.y - 6.f * s }, { c.x + 3.f * s, c.y - 3.f * s });
			Utils::DrawLine(hdc, { c.x - 6.f * s, c.y + 6.f * s }, { c.x - 3.f * s, c.y + 3.f * s });
			Utils::DrawLine(hdc, { c.x + 6.f * s, c.y + 6.f * s }, { c.x + 3.f * s, c.y + 3.f * s });
			break;
		}
		case SkillIcon::DroneAi:
		{
			Utils::DrawRect(hdc, { c.x, c.y + 2.f * s }, { 6.5f * s, 6.5f * s });
			Utils::DrawLine(hdc, { c.x - 4.f * s, c.y - 3.f * s }, { c.x, c.y - 6.5f * s });
			Utils::DrawLine(hdc, { c.x + 4.f * s, c.y - 3.f * s }, { c.x, c.y - 6.5f * s });
			break;
		}
		case SkillIcon::ArcDrone:
		{
			Utils::DrawRect(hdc, { c.x - 2.5f * s, c.y }, { 5.f * s, 5.f * s });
			POINT bolt[3] = { pt(2.f, -5.f), pt(5.f, 0.f), pt(2.f, 5.f) };
			::Polyline(hdc, bolt, 3);
			break;
		}
		case SkillIcon::Crosshair:
		{
			Utils::DrawEllipse(hdc, c, { 10.f * s, 10.f * s });
			Utils::DrawLine(hdc, { c.x - 6.5f * s, c.y }, { c.x + 6.5f * s, c.y });
			Utils::DrawLine(hdc, { c.x, c.y - 6.5f * s }, { c.x, c.y + 6.5f * s });
			break;
		}
		case SkillIcon::Hex:
		{
			POINT hex[6] = {
				pt(0.f, -6.f), pt(5.5f, -3.f), pt(5.5f, 3.f),
				pt(0.f, 6.f), pt(-5.5f, 3.f), pt(-5.5f, -3.f)
			};
			::Polygon(hdc, hex, 6);
			break;
		}
		case SkillIcon::Core:
		{
			Utils::DrawEllipse(hdc, c, { 14.f * s, 14.f * s });
			Utils::DrawLine(hdc, { c.x - 9.f * s, c.y }, { c.x + 9.f * s, c.y });
			Utils::DrawLine(hdc, { c.x, c.y - 9.f * s }, { c.x, c.y + 9.f * s });
			::SelectObject(hdc, brush);
			Utils::DrawEllipse(hdc, c, { 5.f * s, 5.f * s });
			break;
		}
		case SkillIcon::Guardian:
		{
			Utils::DrawEllipse(hdc, c, { 10.f * s, 10.f * s });
			Utils::DrawEllipse(hdc, { c.x + 7.f * s, c.y }, { 3.f * s, 3.f * s });
			Utils::DrawEllipse(hdc, { c.x - 5.f * s, c.y - 5.f * s }, { 3.f * s, 3.f * s });
			Utils::DrawEllipse(hdc, { c.x - 5.f * s, c.y + 5.f * s }, { 3.f * s, 3.f * s });
			break;
		}
		case SkillIcon::Flame:
		{
			POINT flame[4] = { pt(0.f, -7.f), pt(4.5f, 1.f), pt(0.f, 6.f), pt(-4.5f, 1.f) };
			::Polygon(hdc, flame, 4);
			break;
		}
		case SkillIcon::Boomerang:
		{
			POINT boom[4] = { pt(-6.f, -4.f), pt(6.f, -2.f), pt(5.f, 3.f), pt(-5.f, 1.f) };
			::Polyline(hdc, boom, 4);
			Utils::DrawLine(hdc, { c.x - 6.f * s, c.y - 4.f * s }, { c.x - 5.f * s, c.y + 1.f * s });
			break;
		}
		case SkillIcon::Rocket:
		{
			POINT nose[3] = { pt(6.f, 0.f), pt(-2.f, -4.f), pt(-2.f, 4.f) };
			::Polygon(hdc, nose, 3);
			Utils::DrawLine(hdc, { c.x - 6.f * s, c.y - 3.f * s }, { c.x - 2.f * s, c.y });
			Utils::DrawLine(hdc, { c.x - 6.f * s, c.y + 3.f * s }, { c.x - 2.f * s, c.y });
			break;
		}
		case SkillIcon::Mine:
		{
			Utils::DrawEllipse(hdc, c, { 7.f * s, 7.f * s });
			Utils::DrawLine(hdc, { c.x - 5.f * s, c.y }, { c.x + 5.f * s, c.y });
			Utils::DrawLine(hdc, { c.x, c.y - 5.f * s }, { c.x, c.y + 5.f * s });
			Utils::DrawLine(hdc, { c.x - 3.5f * s, c.y - 3.5f * s }, { c.x + 3.5f * s, c.y + 3.5f * s });
			break;
		}
		default:
			Utils::DrawEllipse(hdc, c, { 8.f * s, 8.f * s });
			break;
		}

		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
		::DeleteObject(pen);
		::DeleteObject(brush);
	}
}
