#include "pch.h"
#include "Game/Scenes/ResultScene.h"
#include "SceneManager.h"
#include "Game/Data/StageTable.h"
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
	const bool finalCleared = rep.coreBroken && GetStageDef(rep.stage).isFinalCore;
	const std::wstring btnLabel = finalCleared ? L"CORE DESTROYED -> CLEAR [ENTER]" : L"BACK TO HANGAR [ENTER]";
	const std::wstring nextScene = finalCleared ? L"Clear" : L"Hangar";

	auto* btn = AddObject<UIButton>(Layer::UI, Vec2{ WINDOW_WIDTH * 0.5f, 304.f }, Vec2{ 260.f, 34.f }, btnLabel,
		[nextScene]()
		{
			GET_SINGLE(SceneManager)->LoadScene(nextScene);
		});
	btn->SetColors(RGB(44, 96, 132), RGB(62, 128, 174), RGB(40, 44, 52));
}

void ResultScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::SPACE))
	{
		const RunReport& rep = m_session.GetLastReport();
		const bool finalCleared = rep.coreBroken && GetStageDef(rep.stage).isFinalCore;
		GET_SINGLE(SceneManager)->LoadScene(finalCleared ? L"Clear" : L"Hangar");
	}
}

void ResultScene::OnRender(HDC hdc)
{
	const RunReport& rep = m_session.GetLastReport();

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 44.f }, { 420.f, 32.f },
		rep.coreBroken ? L"RUN COMPLETE - CORE BREACHED!" : L"RUN REPORT",
		rep.coreBroken ? RGB(255, 195, 95) : RGB(150, 220, 255));

	const std::wstring l1 = std::format(L"Stage: {}    Time: {:.1f}s", rep.stage, rep.elapsedSeconds);
	const std::wstring l2 = std::format(L"Minerals Broken: {}    Max Chain Depth: {}", rep.mineralsBroken, rep.maxChainDepth);
	const std::wstring l3 = std::format(L"Earned -> Ore: +{}   Crystal: +{}   CoreShard: +{}",
		rep.earned[ToIndex(Currency::Ore)],
		rep.earned[ToIndex(Currency::Crystal)],
		rep.earned[ToIndex(Currency::CoreShard)]);

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 112.f }, { 520.f, 24.f }, l1, RGB(230, 235, 245));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 144.f }, { 520.f, 24.f }, l2, RGB(230, 235, 245));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 178.f }, { 560.f, 24.f }, l3, RGB(255, 225, 120));

	if (rep.unlockedNextStage)
	{
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 218.f }, { 480.f, 24.f },
			L"NEW LAYER UNLOCKED!", RGB(120, 245, 165));
	}
	if (rep.stageHadCore && !rep.coreBroken)
	{
		const std::wstring coreTxt = std::format(L"Core Remaining HP: {:.0f}", rep.coreHpAfter);
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 246.f }, { 480.f, 24.f }, coreTxt, RGB(255, 130, 120));
	}
}
