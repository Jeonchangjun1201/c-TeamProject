#include "pch.h"
#include "Game/Scenes/ClearScene.h"
#include "SceneManager.h"
#include "Game/Data/RarityTable.h"
#include "Game/Domain/CoreCollection.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/UIButton.h"

ClearScene::ClearScene(GameSession& session, bool codex)
	: m_session(session), m_codex(codex)
{
}

void ClearScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround, RGB(18, 20, 32), false);
	auto* btn = AddObject<UIButton>(Layer::UI, Vec2{ WINDOW_WIDTH * 0.5f, m_codex ? 330.f : 304.f }, Vec2{ 220.f, 34.f },
		L"RETURN TO HANGAR [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
		});
	btn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52));
}

void ClearScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::ESC) || GET_KEYDOWN(Key::TAB))
		GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
}

void ClearScene::OnRender(HDC hdc)
{
	const Progression& prog = m_session.GetProgression();
	if (m_codex)
	{
		const auto recent = m_session.GetLastReport().newCores;
		const COLORREF muted = RGB(137, 154, 182);
		auto label = [hdc](float x, float y, float width, const std::wstring& text, COLORREF color)
		{
			Utils::DrawTextColorBox(hdc, { x, y }, { width, 22.f }, text, color);
		};
		label(320, 21, 600, std::format(L"CORE COLLECTION     {} / 24", std::popcount(prog.coreMask)), RGB(255, 218, 124));
		label(99, 54, 144, L"ORE GRADE", muted);
		for (size_t col = 0; col < CoreCollection::Names.size(); ++col)
		{
			const float x = 222.f + col * 110.f;
			label(x, 54, 107, CoreCollection::Names[col], RGB(214, 235, 255));
		}
		for (size_t row = 0; row < RARITY_COUNT; ++row)
		{
			const auto& grade = RARITY_TABLE[row];
			const COLORREF color = RGB(grade.r, grade.g, grade.b);
			const float y = 82.f + row * 27.f;
			label(99, y, 144, grade.name, color);
			for (size_t col = 0; col < CoreCollection::Names.size(); ++col)
			{
				const int x = 222 + static_cast<int>(col) * 110;
				const auto bit = CoreCollection::Bit(row, col);
				const bool owned = (prog.coreMask & bit) != 0;
				RECT cell{ x - 51, int(y) - 11, x + 51, int(y) + 11 };
				::SetDCBrushColor(hdc, owned ? RGB(grade.r / 5, grade.g / 5, grade.b / 5) : RGB(31, 36, 51));
				::FillRect(hdc, &cell, (HBRUSH)::GetStockObject(DC_BRUSH));
				label(float(x), y, 102, owned ? (recent & bit ? L"NEW" : L"FOUND") :
					L"-", owned ? color : muted);
			}
		}
		label(320, 251, 620, L"Break a glowing core with any weapon to collect it.", RGB(206, 223, 244));
		label(320, 274, 620, L"Follow the arrow. Rarer cores lie farther out.", muted);
		label(320, 296, 620, L"Session only - progress resets when you quit.", muted);
		return;
	}

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 54.f }, { 480.f, 36.f },
		L"24 / 24 CORES - COLLECTION COMPLETE", RGB(255, 220, 110));

	const std::wstring s1 = std::format(L"Total Runs: {}", prog.totalRuns);
	const std::wstring s2 = std::format(L"Total Minerals Broken: {}", prog.totalMineralsBroken);
	const std::wstring s3 = std::format(L"Total Ore Earned: {}", prog.totalOreEarned);
	const std::wstring s4 = std::format(L"Best Chain Depth: {}", prog.bestChainDepth);

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 128.f }, { 420.f, 24.f }, s1, RGB(230, 238, 250));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 158.f }, { 420.f, 24.f }, s2, RGB(230, 238, 250));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 188.f }, { 420.f, 24.f }, s3, RGB(255, 225, 130));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 218.f }, { 420.f, 24.f }, s4, RGB(130, 230, 255));
}
