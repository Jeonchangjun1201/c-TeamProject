#include "pch.h"
#include "Game/Scenes/ClearScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/UIButton.h"

ClearScene::ClearScene(GameSession& session)
	: m_session(session)
{
}

void ClearScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround, RGB(18, 20, 32), false);
	auto* btn = AddObject<UIButton>(Layer::UI, Vec2{ WINDOW_WIDTH * 0.5f, 304.f }, Vec2{ 220.f, 34.f },
		L"RETURN TO HANGAR [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
		});
	btn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52));
}

void ClearScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
}

void ClearScene::OnRender(HDC hdc)
{
	const Progression& prog = m_session.GetProgression();

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 54.f }, { 480.f, 36.f },
		L"CORE BREAKER - MISSION COMPLETE", RGB(255, 220, 110));

	const std::wstring s1 = std::format(L"Total Runs: {}", prog.totalRuns);
	const std::wstring s2 = std::format(L"Total Minerals Broken: {}", prog.totalMineralsBroken);
	const std::wstring s3 = std::format(L"Total Money Earned: {}", prog.totalMoneyEarned);
	const std::wstring s4 = std::format(L"Best Chain Depth: {}", prog.bestChainDepth);

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 128.f }, { 420.f, 24.f }, s1, RGB(230, 238, 250));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 158.f }, { 420.f, 24.f }, s2, RGB(230, 238, 250));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 188.f }, { 420.f, 24.f }, s3, RGB(255, 225, 130));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 218.f }, { 420.f, 24.f }, s4, RGB(130, 230, 255));
}
