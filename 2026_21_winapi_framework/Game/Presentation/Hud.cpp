#include "pch.h"
#include "Game/Presentation/UI/Interface.h"
#include "Game/Data/RarityTable.h"
#include "Game/Presentation/Hud.h"
#include "Game/Data/DepthTable.h"

Hud::Hud(
	const FuelTank& fuel,
	const RunLedger& ledger,
	std::function<Vec2()> getPlayerPos)
	: m_fuel(fuel)
	, m_ledger(ledger)
	, m_getPlayerPos(std::move(getPlayerPos))
{
	SetZOrder(10);
}

namespace
{
	// First visit only — big centered banner. Revisits just pulse the top bar.
	void DrawNewZoneBanner(HDC dc, const RunLedger& ledger)
	{
		using namespace Ui;
		if (ledger.zone < 0 || !ledger.firstVisit)
			return;
		const float t = ledger.GetElapsed() - ledger.zoneStart;
		if (t >= 2.15f)
			return;

		const float phase = std::clamp(std::min(t * 5.f, (2.15f - t) * 4.f), 0.f, 1.f);
		const int y = 79 - int(10 * (1.f - phase));
		const int w = int(45 + 73 * phase);
		Box(dc, 320 - w, y - 25, 2 * w, 50, bg);
		for (int side : { -1, 1 })
		{
			Box(dc, 320 + side * w - 1, y - 25, 2, 50, gold);
			Box(dc, 320 + side * (w - 12) - 10, y - 25, 20, 1, gold);
			Box(dc, 320 + side * (w - 12) - 10, y + 24, 20, 1, gold);
			if (t < 0.9f)
			{
				const float fade = 1.f - t / 0.9f;
				const int reach = int(18 + 28 * fade);
				Box(dc, 320 + side * w, y - 1, side * reach, 2, gold);
				Box(dc, 320 + side * (w + 4), y - 8, side * int(reach * 0.55f), 1, mint);
				Box(dc, 320 + side * (w + 4), y + 7, side * int(reach * 0.55f), 1, mint);
			}
		}
		Text(dc, 320, y - 12, 2 * w, L"새 구역", gold, 11);
		Text(dc, 320, y + 8, 2 * w, ZoneName(ledger.zone), light, 19);
	}
}

void Hud::Render(HDC dc)
{
	using namespace Ui;
	const int saved = ::SaveDC(dc);
	const float depth = m_getPlayerPos ? m_getPlayerPos().Length() : 0.f;
	Box(dc, 0, 0, 640, 34, bg);
	Box(dc, 0, 33, 640, 1, edge);

	const wchar_t* zoneLabel = m_ledger.zone < 0 ? GetDepthZoneName(depth) : ZoneName(m_ledger.zone);
	const float zoneAge = m_ledger.zone < 0 ? 99.f : (m_ledger.GetElapsed() - m_ledger.zoneStart);
	// Soft top-bar pulse on revisit (or after banner); first visit also gets the banner below
	const bool zonePulse = m_ledger.zone >= 0 && zoneAge < 1.35f;
	const float pulse = zonePulse ? std::clamp(1.f - zoneAge / 1.35f, 0.f, 1.f) : 0.f;
	const int zoneSize = 12 + int(3 * pulse);
	const COLORREF zoneColor = zonePulse ? (pulse > 0.4f ? gold : mint) : light;
	constexpr int zoneCx = 39;
	Text(dc, zoneCx, 17, 74, zoneLabel, zoneColor, zoneSize, DT_CENTER, zonePulse);
	if (zonePulse)
	{
		const int lineW = 28 + int(10 * pulse);
		Box(dc, zoneCx - lineW / 2, 28, lineW, 2, zoneColor);
	}

	Text(dc, 113, 17, 76, std::format(L"{:.0f}m", depth), dim);
	const float fuel = std::clamp(m_fuel.GetRatio(), 0.f, 1.f);
	const auto tint = fuel < 0.25f ? coral : mint;
	// Fuel can with a recessed window, hose and nozzle.
	Box(dc, 208, 10, 10, 14, tint); Box(dc, 210, 12, 6, 4, bg);
	Box(dc, 206, 23, 14, 2, tint); Box(dc, 218, 17, 4, 2, tint);
	Box(dc, 221, 12, 2, 7, tint); Box(dc, 219, 10, 3, 3, tint);
	Box(dc, 231, 13, 185, 8, edge);
	Box(dc, 231, 13, int(185 * fuel), 8, tint);
	for (int i = 1; i < 10; ++i) Box(dc, 231 + 185 * i / 10, 13, 1, 8, bg);
	DrawNewZoneBanner(dc, m_ledger);

	const float now = m_ledger.GetElapsed();
	const float age = now - m_ledger.lastKill;
	const int combo = m_ledger.GetCombo();
	if (combo > 0)
	{
		const float pop = std::max(0.f, 1.f - age * 5);
		const int size = 15 + int(5 * pop);
		const auto color = gold;
		const auto text = std::format(L"{}X Combo!", combo);
		const int y = 64 - int(4 * pop);
		Text(dc, 550, y + 1, 160, text, bg, size, DT_RIGHT);
		Text(dc, 549, y, 160, text, color, size, DT_RIGHT);
		Box(dc, 542, 80, 85, 3, edge);
		Box(dc, 542, 80, int(85 * (1.f - age / RunLedger::COMBO_TIMEOUT)), 3, color);
	}
	if (m_ledger.lastDiscovery && now < m_ledger.discoveryUntil)
	{
		const int index = std::countr_zero(m_ledger.lastDiscovery);
		const float left = m_ledger.discoveryUntil - now;
		const int x = 12 - int(35 * std::max(0.f, 1.f - std::min(left, 2.f - left) * 6));
		Box(dc, x, 302, 211, 46, bg);
		Box(dc, x, 302, 3, 46, Grade(index / 4));
		CoreIcon(dc, x + 27, 325, index, 15 + int(4 * std::max(0.f, left - 1.4f)));
		const auto& grade = RARITY_TABLE[index / 4];
		Text(dc, x + 126, 316, 154, std::format(L"{} {} 코어 발견", grade.name, CoreCollection::Names[index % 4]), light, 12, DT_LEFT);
		const auto mask = m_ledger.cores.known | m_ledger.cores.found;
		Text(dc, x + 126, 335, 154, CoreCollection::Complete(mask, index % 4) ? L"계열 완성 · 보너스 적용" : L"계열 수집 진행 중", mint, 10, DT_LEFT);
	}
	::RestoreDC(dc, saved);
}
