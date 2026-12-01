#include "pch.h"
#include "Game/Scenes/ResultScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/UIButton.h"

ResultScene::ResultScene(GameSession& session)
	: m_session(session)
{
}

void ResultScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround, RGB(15, 18, 28), false);
	auto* btn = AddObject<UIButton>(Layer::UI, Vec2{ WINDOW_WIDTH * 0.5f, 304.f }, Vec2{ 260.f, 34.f }, L"BACK TO SKILLS [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
		});
	btn->SetColors(RGB(44, 96, 132), RGB(62, 128, 174), RGB(40, 44, 52));
}

void ResultScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::SPACE))
	{
		GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
	}
}

void ResultScene::OnRender(HDC hdc)
{
	const RunReport& rep = m_session.GetLastReport();

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 44.f }, { 420.f, 32.f },
		L"MINING REPORT", RGB(150, 220, 255));

	const std::wstring mined = std::format(L"Minerals mined: {}", rep.mineralsBroken);
	const std::wstring earnings = std::format(L"Earned: {} Ore    {} Crystal",
		rep.earned[ToIndex(Currency::Ore)], rep.earned[ToIndex(Currency::Crystal)]);
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 112.f }, { 520.f, 24.f }, mined, RGB(230, 235, 245));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 150.f }, { 520.f, 24.f }, earnings, RGB(255, 225, 120));
}
