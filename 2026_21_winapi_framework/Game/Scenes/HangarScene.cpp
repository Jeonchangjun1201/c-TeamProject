#include "pch.h"
#include "Game/Scenes/HangarScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
<<<<<<< Updated upstream
#include "Game/Presentation/UI/SkillTooltipView.h"
=======
#include "Game/Presentation/UI/CodexPanel.h"
>>>>>>> Stashed changes
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/UIButton.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

HangarScene::HangarScene(GameSession& session)
	: m_session(session)
{
}

void HangarScene::Init()
{
<<<<<<< Updated upstream
	AddObject<Backdrop>(Layer::BackGround, RGB(11, 13, 20), false);
=======
	m_session.SyncUnlockGates();

	AddObject<Backdrop>(Layer::BackGround, RGB(11, 13, 20), false);

>>>>>>> Stashed changes
	auto* treeView = AddObject<SkillTreeView>(Layer::UI, m_session.GetUpgrades(), m_session.GetWallet());
	AddObject<SkillTooltipView>(Layer::UI, *treeView, m_session.GetUpgrades(), m_session.GetWallet());

<<<<<<< Updated upstream
	for (size_t i = 0; i < UPGRADE_COUNT; ++i)
=======
	for (const UpgradeDef& def : UPGRADE_TABLE)
>>>>>>> Stashed changes
	{
		const UpgradeId id = UPGRADE_TABLE[i].id;
		auto* node = AddObject<UpgradeNodeView>(
			Layer::UI,
			id,
			m_session.GetUpgrades(),
			m_session.GetWallet(),
			[this](UpgradeId target)
			{
				return m_session.BuyUpgrade(target);
			});
		treeView->TrackNode(node);
	}

<<<<<<< Updated upstream
	auto* launchBtn = AddObject<UIButton>(Layer::UI, Vec2{ 544.f, 336.f }, Vec2{ 164.f, 28.f }, L"DIVE [ENTER]",
=======
	auto* codexBtn = AddObject<UIButton>(Layer::UI,
		Vec2{ 78.f, HANGAR_DOCK_Y }, Vec2{ 120.f, 26.f }, L"도감 [C]",
		[this]()
		{
			if (m_codex)
				m_codex->Toggle();
		});
	codexBtn->SetColors(RGB(70, 90, 130), RGB(95, 120, 170), RGB(40, 44, 52));
	codexBtn->SetZOrder(3);

	auto* launchBtn = AddObject<UIButton>(Layer::UI,
		Vec2{ 562.f, HANGAR_DOCK_Y }, Vec2{ 140.f, 26.f }, L"잠수 [ENTER]",
>>>>>>> Stashed changes
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Run");
		});
	launchBtn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52));
	launchBtn->SetZOrder(3);

<<<<<<< Updated upstream
	if (m_session.GetProgression().coreCleared)
	{
		auto* clearBtn = AddObject<UIButton>(Layer::UI, Vec2{ 396.f, 336.f }, Vec2{ 110.f, 24.f }, L"CLEAR STATS",
			[]()
			{
				GET_SINGLE(SceneManager)->LoadScene(L"Clear");
			});
		clearBtn->SetZOrder(3);
	}
=======
	m_codex = AddObject<CodexPanel>(Layer::UI, m_session.GetProgression());
>>>>>>> Stashed changes
}

void HangarScene::OnUpdate()
{
<<<<<<< Updated upstream
=======
	if (GET_KEYDOWN(Key::C) && m_codex)
		m_codex->Toggle();

	if (m_codex && m_codex->IsOpen())
		return;

>>>>>>> Stashed changes
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Run");
	else if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void HangarScene::OnRender(HDC hdc)
{
<<<<<<< Updated upstream
	const auto& prog = m_session.GetProgression();

	Utils::DrawTextColorBox(hdc, { 582.f, 18.f }, { 96.f, 16.f },
		L"[ESC] Title", RGB(130, 142, 162), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	const std::wstring depthText = (prog.bestDepth > 0)
		? std::format(L"BEST {:.0f}m", static_cast<float>(prog.bestDepth))
		: L"BEST --";
	Utils::DrawTextColorBox(hdc, { 78.f, 336.f }, { 120.f, 24.f }, depthText, RGB(225, 234, 248));
	Utils::DrawTextColorBox(hdc, { 250.f, 336.f }, { 250.f, 24.f },
		L"Farther ore is rarer. Fuel ends the dive.", RGB(150, 168, 190));
=======
	if (m_codex && m_codex->IsOpen())
		return;

	Utils::DrawTextColorBox(hdc, { 582.f, 16.f }, { 100.f, 16.f },
		L"[ESC] 타이틀", RGB(130, 142, 162), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, HANGAR_DOCK_Y - 22.f },
		{ 420.f, 14.f },
		L"바깥 고리 = 더 깊은 존  ·  잠수: WASD / 클릭 채굴",
		RGB(140, 165, 185));
>>>>>>> Stashed changes
}
