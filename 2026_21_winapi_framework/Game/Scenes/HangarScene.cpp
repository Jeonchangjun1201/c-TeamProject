#include "pch.h"
#include "Game/Scenes/HangarScene.h"
#include "SceneManager.h"
#include "Game/Data/StageTable.h"
#include "Game/Data/UpgradeTable.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/UIButton.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

HangarScene::HangarScene(GameSession& session)
	: m_session(session)
{
}

void HangarScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround, RGB(16, 20, 30), false);
	auto* treeView = AddObject<SkillTreeView>(Layer::UI, m_session.GetUpgrades(), m_session.GetWallet());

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

	m_prevStageBtn = AddObject<UIButton>(Layer::UI, Vec2{ 62.f, 326.f }, Vec2{ 30.f, 26.f }, L"<",
		[this]()
		{
			m_session.SelectStage(m_session.GetProgression().selectedStage - 1);
		});
	m_prevStageBtn->SetZOrder(3);

	m_nextStageBtn = AddObject<UIButton>(Layer::UI, Vec2{ 238.f, 326.f }, Vec2{ 30.f, 26.f }, L">",
		[this]()
		{
			m_session.SelectStage(m_session.GetProgression().selectedStage + 1);
		});
	m_nextStageBtn->SetZOrder(3);

	auto* launchBtn = AddObject<UIButton>(Layer::UI, Vec2{ 535.f, 326.f }, Vec2{ 165.f, 32.f }, L"LAUNCH RUN [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Run");
		});
	launchBtn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52));
	launchBtn->SetZOrder(3);

	if (m_session.GetProgression().coreCleared)
	{
		auto* clearBtn = AddObject<UIButton>(Layer::UI, Vec2{ 360.f, 326.f }, Vec2{ 120.f, 26.f }, L"CLEAR STATS",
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
	// Scene::Render runs Object::Render before OnRender; OnRender draws the top bar and stage text overlay.
	const auto& wallet = m_session.GetWallet();
	const auto& prog = m_session.GetProgression();
	const StageDef& stageDef = GetStageDef(prog.selectedStage);

	RECT topBar{ 0, 0, WINDOW_WIDTH, 34 };
	HBRUSH barBrush = ::CreateSolidBrush(RGB(22, 26, 36));
	::FillRect(hdc, &topBar, barBrush);
	::DeleteObject(barBrush);

	Utils::DrawTextColor(hdc, { 12.f, 9.f }, L"HANGAR  -  UPGRADE TREE", RGB(255, 220, 120));

	const std::wstring resText = std::format(L"Ore: {}   Crystal: {}   CoreShard: {}",
		wallet.Get(Currency::Ore),
		wallet.Get(Currency::Crystal),
		wallet.Get(Currency::CoreShard));
	Utils::DrawTextColorBox(hdc, { 455.f, 17.f }, { 340.f, 22.f }, resText, RGB(180, 230, 255),
		DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	const std::wstring stageText = std::format(L"{}  ({}/{})",
		stageDef.name, prog.selectedStage, prog.unlockedStage);
	Utils::DrawTextColorBox(hdc, { 150.f, 326.f }, { 142.f, 26.f }, stageText, RGB(230, 238, 250));
}
