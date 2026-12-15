#include "pch.h"
#include "Game/Scenes/HangarScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/UIButton.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

HangarScene::HangarScene(GameSession& session)
	: m_session(session) // 지갑·스킬 레벨 등 게임 실행중에 유지되는 세션
{
}

void HangarScene::Init()
{
	// 배경만 (깊이 링은 Run에서만 그림 → drawDepthRings = false)
	AddObject<Backdrop>(Layer::BackGround, RGB(11, 13, 20), false);

	// 궤도·연결선·정보창·머니 표시. 노드는 아래에서 따로 만들고 TrackNode로 연결
	auto* treeView = AddObject<SkillTreeView>(Layer::UI, m_session.GetUpgrades(), m_session.GetWallet());

	// 테이블에 있는 스킬마다 원형 노드 UI 1개 생성 후 람다 및 세션등 연동
	for (const UpgradeDef& def : UPGRADE_TABLE)
	{
		auto* node = AddObject<UpgradeNodeView>(
			Layer::UI,
			def.id,
			m_session.GetUpgrades(),
			m_session.GetWallet(),
			// 클릭 시 이 람다로 "어떤 스킬을 살지"만 전달 -> 세션이 돈·레벨 처리
			[this](UpgradeId target)
			{
				m_session.BuyUpgrade(target);
			});
		treeView->TrackNode(node); // 호버 시 정보창에 쓸 수 있게 포인터 등록
	}

	// DIVE(Start) 버튼: Run 씬으로 전환
	auto* launchBtn = AddObject<UIButton>(Layer::UI, Vec2{ 544.f, 336.f }, Vec2{ 164.f, 28.f }, L"DIVE [ENTER]",
		[]()
		{
			GET_SINGLE(SceneManager)->LoadScene(L"Run");
		});
	launchBtn->SetColors(RGB(42, 118, 86), RGB(58, 156, 112), RGB(40, 44, 52)); // 일반 / 호버 / 비활성
	launchBtn->SetZOrder(3); // 노드(2)보다 위
}

void HangarScene::OnUpdate()
{
	// 키보드 단축: Enter = Start, Esc = 타이틀
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Run");
	else if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void HangarScene::OnRender(HDC hdc)
{
	// 씬 전용 안내 텍스트 (오브젝트가 아닌 여기서 직접 그림)
	Utils::DrawTextColorBox(hdc, { 582.f, 18.f }, { 96.f, 16.f },
		L"[ESC] Title", RGB(130, 142, 162), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	Utils::DrawTextColorBox(hdc, { 205.f, 336.f }, { 370.f, 24.f },
		L"WASD to move. Left click to mine. Esc to cash out.", RGB(150, 168, 190));
}
