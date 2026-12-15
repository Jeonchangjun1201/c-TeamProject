#include "pch.h"
#include "Game/Presentation/Hud.h"
#include "Game/Data/DepthTable.h"

Hud::Hud(
	const FuelTank& fuel,
	const RunLedger& ledger,
	const ComboOverdrive& overdrive,
	const ICamera& camera,
	const IMineralQuery& query,
	const IFeatureFlags& features,
	std::function<Vec2()> getPlayerPos,
	std::function<float()> getDashRatio)
	: m_fuel(fuel)
	, m_ledger(ledger)
	, m_overdrive(overdrive)
	, m_camera(camera)
	, m_query(query)
	, m_features(features)
	, m_getPlayerPos(std::move(getPlayerPos))
	, m_getDashRatio(std::move(getDashRatio))
{
	SetZOrder(10);
	m_barBrush = ::CreateSolidBrush(RGB(18, 22, 32));
	m_gaugeBgBrush = ::CreateSolidBrush(RGB(36, 42, 56));
	m_gaugeFgBrush = ::CreateSolidBrush(RGB(80, 215, 145));
	m_gaugeLowBrush = ::CreateSolidBrush(RGB(240, 95, 85));
	m_overdriveBrush = ::CreateSolidBrush(RGB(255, 165, 55));
	m_dashReadyBrush = ::CreateSolidBrush(RGB(100, 235, 255));
	m_dashChargeBrush = ::CreateSolidBrush(RGB(65, 115, 145));
	m_compassPen = ::CreatePen(PS_SOLID, 2, RGB(255, 110, 75));
}

Hud::~Hud()
{
	if (m_barBrush) ::DeleteObject(m_barBrush);
	if (m_gaugeBgBrush) ::DeleteObject(m_gaugeBgBrush);
	if (m_gaugeFgBrush) ::DeleteObject(m_gaugeFgBrush);
	if (m_gaugeLowBrush) ::DeleteObject(m_gaugeLowBrush);
	if (m_overdriveBrush) ::DeleteObject(m_overdriveBrush);
	if (m_dashReadyBrush) ::DeleteObject(m_dashReadyBrush);
	if (m_dashChargeBrush) ::DeleteObject(m_dashChargeBrush);
	if (m_compassPen) ::DeleteObject(m_compassPen);
}

void Hud::RenderCoreCompass(HDC hdc, Vec2 playerPos) const
{
	auto coreOpt = m_query.GetCoreWorldPos();
	if (!coreOpt.has_value())
		return;

	const Vec2 corePos = *coreOpt;
	const Vec2 toCore = corePos - playerPos;
	const float dist = toCore.Length();
	if (dist < 1.f)
		return;

	const Vec2 dir = toCore / dist;
	const Vec2 playerSc = m_camera.WorldToScreen(playerPos);

	if (m_camera.IsVisible(corePos, -24.f))
	{
		const Vec2 coreSc = m_camera.WorldToScreen(corePos);
		Utils::DrawTextColorBox(hdc, { coreSc.x, coreSc.y - 42.f }, { 90.f, 14.f }, L"DEEP CORE", RGB(255, 130, 95));
		return;
	}

	// Arrow orbiting player on screen pointing toward buried Core
	const Vec2 anchor = playerSc + dir * 52.f;
	const Vec2 tip = anchor + dir * 10.f;
	const Vec2 perp{ -dir.y, dir.x };
	const Vec2 left = anchor - dir * 2.f + perp * 5.f;
	const Vec2 right = anchor - dir * 2.f - perp * 5.f;

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_compassPen);
	Utils::DrawLine(hdc, left, tip);
	Utils::DrawLine(hdc, right, tip);
	Utils::DrawLine(hdc, left, right);
	::SelectObject(hdc, oldPen);

	const std::wstring distTxt = std::format(L"CORE {:.0f}m", dist);
	Utils::DrawTextColorBox(hdc, anchor + dir * 20.f, { 84.f, 14.f }, distTxt, RGB(255, 140, 100));
}

void Hud::RenderBuildSummary(HDC hdc) const
{
	std::wstring tags;
	if (m_features.Has(FeatureId::AreaBlast)) tags += L"[충격파] ";
	if (m_features.Has(FeatureId::ChainLightning)) tags += L"[체인] ";
	if (m_features.Has(FeatureId::LaserBeam)) tags += L"[레이저] ";
	if (m_features.Has(FeatureId::OrbitGuardian)) tags += L"[궤도] ";
	if (m_features.Has(FeatureId::FlameField)) tags += L"[화염] ";
	if (m_features.Has(FeatureId::Boomerang)) tags += L"[부메랑] ";
	if (m_features.Has(FeatureId::OreRocket)) tags += L"[로켓] ";
	if (m_features.Has(FeatureId::MineField)) tags += L"[지뢰] ";
	if (tags.empty())
		return;
	Utils::DrawTextColor(hdc, { 8.f, 36.f }, tags, RGB(170, 200, 230));
}

void Hud::Render(HDC hdc)
{
	const Vec2 playerPos = m_getPlayerPos ? m_getPlayerPos() : Vec2{};
	RenderCoreCompass(hdc, playerPos);

	// Top bar
	RECT topBar{ 0, 0, WINDOW_WIDTH, 34 };
	::FillRect(hdc, &topBar, m_barBrush);

	const float depth = playerPos.Length();
	const float depthMult = GetDepthRewardMultiplier(depth);
	const std::wstring depthTxt = std::format(L"{}  {:.0f}m (x{:.1f})",
		GetDepthZoneName(depth), depth, depthMult);
	Utils::DrawTextColor(hdc, { 8.f, 9.f }, depthTxt, RGB(255, 220, 120));

	// Fuel gauge
	const float fuelRatio = m_fuel.GetRatio();
	RECT bg{ 226, 9, 386, 25 };
	::FillRect(hdc, &bg, m_gaugeBgBrush);
	const int fillW = static_cast<int>((bg.right - bg.left - 2) * fuelRatio);
	if (fillW > 0)
	{
		RECT fg{ bg.left + 1, bg.top + 1, bg.left + 1 + fillW, bg.bottom - 1 };
		HBRUSH fuelBrush = m_overdrive.IsOverdrive() ? m_overdriveBrush
			: (fuelRatio < 0.25f ? m_gaugeLowBrush : m_gaugeFgBrush);
		::FillRect(hdc, &fg, fuelBrush);
	}
	const std::wstring fuelTxt = m_overdrive.IsOverdrive()
		? std::format(L"OVERDRIVE  {:.1f}s", m_fuel.GetRemaining())
		: std::format(L"FUEL {:.1f}s", m_fuel.GetRemaining());
	Utils::DrawTextColorBox(hdc, { 306.f, 17.f }, { 160.f, 16.f }, fuelTxt, RGB(245, 248, 255));

	// Earnings
	const std::wstring statTxt = std::format(L"Ore:+{}  Cry:+{}  Shd:+{}",
		m_ledger.GetEarned(Currency::Ore),
		m_ledger.GetEarned(Currency::Crystal),
		m_ledger.GetEarned(Currency::CoreShard));
	Utils::DrawTextColorBox(hdc, { 514.f, 17.f }, { 244.f, 20.f }, statTxt, RGB(180, 232, 255),
		DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	RenderBuildSummary(hdc);

	// Bottom tactical strip (Dash + Combo/Heat + Controls)
	RECT botBar{ 0, WINDOW_HEIGHT - 26, WINDOW_WIDTH, WINDOW_HEIGHT };
	::FillRect(hdc, &botBar, m_barBrush);

	// Dash gauge
	const float dashRatio = m_getDashRatio ? m_getDashRatio() : 1.f;
	RECT dashBg{ 10, WINDOW_HEIGHT - 20, 146, WINDOW_HEIGHT - 6 };
	::FillRect(hdc, &dashBg, m_gaugeBgBrush);
	const int dashW = static_cast<int>((dashBg.right - dashBg.left - 2) * dashRatio);
	if (dashW > 0)
	{
		RECT dashFg{ dashBg.left + 1, dashBg.top + 1, dashBg.left + 1 + dashW, dashBg.bottom - 1 };
		::FillRect(hdc, &dashFg, dashRatio >= 0.99f ? m_dashReadyBrush : m_dashChargeBrush);
	}
	Utils::DrawTextColorBox(hdc, { 78.f, WINDOW_HEIGHT - 13.f }, { 136.f, 14.f },
		dashRatio >= 0.99f ? L"DASH READY [RClick]" : L"DASH CHARGING...", RGB(15, 22, 32));

	// Combo & Heat / Overdrive gauge
	RECT heatBg{ 166, WINDOW_HEIGHT - 20, 356, WINDOW_HEIGHT - 6 };
	::FillRect(hdc, &heatBg, m_gaugeBgBrush);
	const int heatW = static_cast<int>((heatBg.right - heatBg.left - 2) * m_overdrive.GetHeat());
	if (heatW > 0)
	{
		RECT heatFg{ heatBg.left + 1, heatBg.top + 1, heatBg.left + 1 + heatW, heatBg.bottom - 1 };
		::FillRect(hdc, &heatFg, m_overdrive.IsOverdrive() ? m_overdriveBrush : m_gaugeLowBrush);
	}
	const std::wstring comboTxt = m_overdrive.IsOverdrive()
		? std::format(L"OVERDRIVE!  COMBO {} (x{:.1f})", m_overdrive.GetCombo(), m_overdrive.GetRewardMultiplier())
		: std::format(L"HEAT  COMBO {} (x{:.1f})", m_overdrive.GetCombo(), m_overdrive.GetRewardMultiplier());
	Utils::DrawTextColorBox(hdc, { 261.f, WINDOW_HEIGHT - 13.f }, { 190.f, 14.f }, comboTxt, RGB(245, 248, 255));

	// Controls hint
	Utils::DrawTextColorBox(hdc, { 500.f, WINDOW_HEIGHT - 13.f }, { 265.f, 14.f },
		L"[WASD] Move  [LClick] Mine  [RClick/Shift] Dash  [ESC] End",
		RGB(150, 165, 185), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}
