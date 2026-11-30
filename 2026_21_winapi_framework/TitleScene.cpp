#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
void TitleScene::Init()
{
}

void TitleScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::SPACE))
		GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
}

void TitleScene::OnRender(HDC hdc)
{
	::PatBlt(hdc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, BLACKNESS);
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - 24.f }, { (float)WINDOW_WIDTH, 40.f },
		L"CORE BREAKER", RGB(255, 220, 120));
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 16.f }, { (float)WINDOW_WIDTH, 30.f },
		L"Press ENTER to Launch", RGB(200, 210, 225));
}
