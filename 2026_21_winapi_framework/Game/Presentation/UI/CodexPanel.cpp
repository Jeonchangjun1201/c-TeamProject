#include "pch.h"
#include "Game/Presentation/UI/CodexPanel.h"
#include "Game/Data/DepthTable.h"
#include "Game/Data/RarityTable.h"

CodexPanel::CodexPanel(const Progression& progression)
	: m_progression(progression)
{
	SetZOrder(8);
}

void CodexPanel::Update()
{
	if (!m_open)
		return;
	if (GET_KEYDOWN(Key::TAB))
		m_bandFilter = (m_bandFilter + 1) % (static_cast<int>(DEPTH_BANDS.size()) + 1);
}

void CodexPanel::Render(HDC hdc)
{
	if (!m_open)
		return;

	HBRUSH dim = ::CreateSolidBrush(RGB(8, 10, 16));
	RECT full{ 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
	::FillRect(hdc, &full, dim);
	::DeleteObject(dim);

	HBRUSH panel = ::CreateSolidBrush(RGB(18, 22, 34));
	HPEN edge = ::CreatePen(PS_SOLID, 1, RGB(80, 100, 130));
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, panel);
	HPEN oldPen = (HPEN)::SelectObject(hdc, edge);
	Utils::DrawRect(hdc, { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.5f },
		{ WINDOW_WIDTH - 48.f, WINDOW_HEIGHT - 36.f });
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
	::DeleteObject(edge);
	::DeleteObject(panel);

	Utils::DrawTextColor(hdc, { 40.f, 28.f }, L"광물 도감", RGB(255, 220, 120));
	Utils::DrawTextColor(hdc, { 40.f, 48.f },
		std::format(L"특수 코어: {}    [TAB] 존 필터    [C] 닫기",
			m_progression.specialCoresCollected),
		RGB(180, 200, 220));

	const wchar_t* filterName = m_bandFilter == 0 ? L"전체" : DEPTH_BANDS[m_bandFilter - 1].zoneName;
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH - 100.f, 36.f }, { 140.f, 16.f },
		std::format(L"필터: {}", filterName), RGB(160, 210, 180),
		DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	float yL = 78.f;
	float yR = 78.f;
	const float midX = WINDOW_WIDTH * 0.5f + 8.f;
	for (size_t i = 0; i < MINERAL_COUNT; ++i)
	{
		const MineralDef& def = MINERAL_TABLE[i];
		if (m_bandFilter > 0)
		{
			const int band = m_bandFilter - 1;
			const int rarity = static_cast<int>(ToIndex(def.rarity));
			if (rarity < band - 1 || rarity > band + 2)
				continue;
		}

		const auto& entry = m_progression.mineralCodex[i];
		const std::wstring name = entry.discovered ? def.name : L"???";
		const std::wstring line = entry.discovered
			? std::format(L"{} [{}] 최대r {:.1f} x{}",
				name, GetRarityDef(def.rarity).name, entry.maxRadiusSeen, entry.killCount)
			: std::format(L"{} [{}]", name, GetRarityDef(def.rarity).name);

		const bool rightCol = (i % 2) == 1;
		float& y = rightCol ? yR : yL;
		const float x = rightCol ? midX : 40.f;
		Utils::DrawTextColor(hdc, { x, y }, line,
			entry.discovered ? RGB(230, 235, 245) : RGB(110, 120, 140));
		y += 18.f;
	}
}
