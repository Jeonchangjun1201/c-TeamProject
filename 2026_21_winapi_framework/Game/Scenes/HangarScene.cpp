#include "pch.h"
#include "Game/Scenes/HangarScene.h"
#include "SceneManager.h"
#include "Game/Data/StageTable.h"
#include "Game/Data/UpgradeTable.h"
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

	m_prevStageBtn = AddObject<UIButton>(Layer::UI, Vec2{ 32.f, 336.f }, Vec2{ 26.f, 24.f }, L"<",
		[this]()
		{
			m_session.SelectStage(m_session.GetProgression().selectedStage - 1);
		});
	m_prevStageBtn->SetZOrder(3);

	m_nextStageBtn = AddObject<UIButton>(Layer::UI, Vec2{ 218.f, 336.f }, Vec2{ 26.f, 24.f }, L">",
		[this]()
		{
			m_session.SelectStage(m_session.GetProgression().selectedStage + 1);
		});
	m_nextStageBtn->SetZOrder(3);

	auto* launchBtn = AddObject<UIButton>(Layer::UI, Vec2{ 544.f, 336.f }, Vec2{ 164.f, 28.f }, L"DIVE TO CORE [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Run");
		});
	launchBtn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52));
	launchBtn->SetZOrder(3);

	if (m_session.GetProgression().coreCleared)
	{
		auto* clearBtn = AddObject<UIButton>(Layer::UI, Vec2{ 396.f, 336.f }, Vec2{ 110.f, 24.f }, L"CLEAR STATS",
			[]()
			{
				GET_SINGLE(SceneManager)->LoadScene(L"Clear");
			});
		clearBtn->SetZOrder(3);
	}
}

void HangarScene::OnUpdate()
{
	const auto& prog = m_session.GetProgression();
	if (m_prevStageBtn) m_prevStageBtn->SetEnabled(prog.selectedStage > 1);
	if (m_nextStageBtn) m_nextStageBtn->SetEnabled(prog.selectedStage < prog.unlockedStage);

	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Run");
	else if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void HangarScene::OnRender(HDC hdc)
{
	const auto& prog = m_session.GetProgression();
	const StageDef& stageDef = GetStageDef(prog.selectedStage);

	// Top-right subtle back hint (matches Fallen Order minimal corner chrome)
	Utils::DrawTextColorBox(hdc, { 582.f, 18.f }, { 96.f, 16.f },
		L"[ESC] Title", RGB(130, 142, 162), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	// Bottom-left selected stage text between < and > buttons
	const std::wstring stageText = std::format(L"{} ({}/{})",
		stageDef.name, prog.selectedStage, prog.unlockedStage);
	Utils::DrawTextColorBox(hdc, { 125.f, 336.f }, { 154.f, 24.f }, stageText, RGB(225, 234, 248));
}
