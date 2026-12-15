#include "pch.h"
#include "Game/Scenes/ResultScene.h"
#include "SceneManager.h"
#include "Game/Domain/CoreCollection.h"
#include "Game/Data/RarityTable.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/UIButton.h"

ResultScene::ResultScene(GameSession& session)
	: m_session(session)
{
}

void ResultScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround, RGB(15, 18, 28), false);
	const RunReport& rep = m_session.GetLastReport();
	const std::wstring btnLabel = rep.completedCollection ? L"COLLECTION COMPLETE [ENTER]" : L"BACK TO HANGAR [ENTER]";
	const std::wstring nextScene = rep.completedCollection ? L"Clear" : L"Hangar";

	auto* btn = AddObject<UIButton>(Layer::UI, Vec2{ WINDOW_WIDTH * 0.5f, 304.f }, Vec2{ 260.f, 34.f }, btnLabel,
		[nextScene]()
		{
			GET_SINGLE(SceneManager)->LoadScene(nextScene);
		});
	btn->SetColors(RGB(44, 96, 132), RGB(62, 128, 174), RGB(40, 44, 52));
}

void ResultScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::TAB))
		GET_SINGLE(SceneManager)->LoadScene(L"Codex");
	else if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::SPACE))
	{
		const RunReport& rep = m_session.GetLastReport();
		GET_SINGLE(SceneManager)->LoadScene(rep.completedCollection ? L"Clear" : L"Hangar");
	}
}

void ResultScene::OnRender(HDC hdc)
{
	const RunReport& rep = m_session.GetLastReport();

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 44.f }, { 420.f, 32.f },
		rep.completedCollection ? L"ALL 24 CORES DISCOVERED!" : L"RUN REPORT",
		rep.completedCollection ? RGB(255, 195, 95) : RGB(150, 220, 255));

	const std::wstring l1 = std::format(L"Farthest: {:.0f}m    Time: {:.1f}s", rep.maxDistance, rep.elapsedSeconds);
	const std::wstring l2 = std::format(L"Minerals Broken: {}    Max Chain Depth: {}", rep.mineralsBroken, rep.maxChainDepth);
	const std::wstring l3 = std::format(L"Earned -> Ore: +{}   Crystal: +{}   CoreShard: +{}",
		rep.earned[ToIndex(Currency::Ore)],
		rep.earned[ToIndex(Currency::Crystal)],
		rep.earned[ToIndex(Currency::CoreShard)]);

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 112.f }, { 520.f, 24.f }, l1, RGB(230, 235, 245));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 144.f }, { 520.f, 24.f }, l2, RGB(230, 235, 245));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 178.f }, { 560.f, 24.f }, l3, RGB(255, 225, 120));

	Utils::DrawTextColorBox(hdc, { 320.f, 252.f }, { 540.f, 24.f },
		std::format(L"NEW +{}     COLLECTION  {} / 24     [TAB] Codex",
			std::popcount(rep.newCores), std::popcount(m_session.GetProgression().coreMask)), RGB(116, 236, 202));
	if (rep.coreBroken)
	{
		std::wstring coreTxt;
		for (size_t tier = 0; tier < RARITY_COUNT; ++tier)
		{
			const auto mask = 15u * CoreCollection::Bit(tier, 0);
			if (!(rep.newCores & mask)) continue;
			const int count = std::popcount(m_session.GetProgression().coreMask & mask);
			coreTxt += std::format(L"{} {}/4    ", RARITY_TABLE[tier].name, count);
		}
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 220.f }, { 480.f, 24.f }, coreTxt, RGB(255, 150, 120));
	}
}
