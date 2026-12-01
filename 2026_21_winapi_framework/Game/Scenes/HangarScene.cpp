#include "pch.h"
#include "Game/Scenes/HangarScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/SkillTooltipView.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/UIButton.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

HangarScene::HangarScene(GameSession& session)
	: m_session(session)
{
}

void HangarScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround, RGB(11, 13, 20), false);
	auto* treeView = AddObject<SkillTreeView>(Layer::UI, m_session.GetUpgrades(), m_session.GetWallet());
	AddObject<SkillTooltipView>(Layer::UI, *treeView, m_session.GetUpgrades(), m_session.GetWallet());

	for (size_t i = 0; i < UPGRADE_COUNT; ++i)
	{
		const UpgradeId id = UPGRADE_TABLE[i].id;
		if (!IsMiningUpgrade(id))
			continue;

		auto* node = AddObject<UpgradeNodeView>(
			Layer::UI,
			id,
			m_session.GetUpgrades(),
			m_session.GetWallet(),
			[this](UpgradeId target)
			{
				m_session.BuyUpgrade(target);
			});
		treeView->TrackNode(node);
	}

	auto* launchBtn = AddObject<UIButton>(Layer::UI, Vec2{ 544.f, 336.f }, Vec2{ 164.f, 28.f }, L"DIVE [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Run");
		});
	launchBtn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52));
	launchBtn->SetZOrder(3);

}

void HangarScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Run");
	else if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void HangarScene::OnRender(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, { 582.f, 18.f }, { 96.f, 16.f },
		L"[ESC] Title", RGB(130, 142, 162), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	Utils::DrawTextColorBox(hdc, { 205.f, 336.f }, { 370.f, 24.f },
		L"WASD to move. Left click to mine. Esc to cash out.", RGB(150, 168, 190));
}
