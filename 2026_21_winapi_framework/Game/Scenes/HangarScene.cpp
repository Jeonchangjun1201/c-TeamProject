#include "pch.h"
#include "Game/Scenes/HangarScene.h"
#include "SceneManager.h"
#include "Game/Domain/CoreCollection.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/Interface.h"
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
	auto* treeView = AddObject<SkillTreeView>(Layer::UI, m_session.GetUpgrades(), m_session.GetWallet(), m_session.GetProgression().coreMask);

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

	treeView->ShowPage(0);
	const wchar_t* tabs[]={L"채굴 · 탐사",L"에너지",L"드론"};
	for (int page=0;page<3;++page)
	{
		auto* tab=AddObject<UIButton>(Layer::UI,Vec2{76.f+page*130,20},Vec2{124,24},tabs[page],
			[treeView,page](){ treeView->ShowPage(page); });
		tab->SetColors(Ui::slate,Ui::edge,Ui::bg);
	}
	auto* launch=AddObject<UIButton>(Layer::UI,Vec2{520,335},Vec2{216,30},L"탐사 시작  [Enter]",
		[](){ GET_SINGLE(SceneManager)->LoadScene(L"Run"); });
	launch->SetColors(RGB(23,106,89),RGB(29,139,117),Ui::edge);
	AddObject<UIButton>(Layer::UI,Vec2{310,335},Vec2{185,30},
		std::format(L"도감  {} / 24   [Tab]",std::popcount(m_session.GetProgression().coreMask)),
		[](){GET_SINGLE(SceneManager)->LoadScene(L"Codex");});
}

void HangarScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::TAB))
		GET_SINGLE(SceneManager)->LoadScene(L"Codex");
	else if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Run");
	else if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void HangarScene::OnRender(HDC hdc)
{
	Ui::Text(hdc,108,335,207,std::format(L"[Esc] 타이틀     최고 {}m",m_session.GetProgression().bestDepth),Ui::dim,11);
}
