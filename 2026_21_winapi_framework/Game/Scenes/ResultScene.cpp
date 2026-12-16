#include "pch.h"
#include "Game/Presentation/UI/Interface.h"
#include "Game/Scenes/ResultScene.h"
#include "SceneManager.h"
#include "Game/Domain/CoreCollection.h"
#include "Game/Data/RarityTable.h"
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
	const std::wstring btnLabel = rep.completedCollection ? L"완료 기록 [Enter]" : L"격납고로 [Enter]";
	const std::wstring nextScene = rep.completedCollection ? L"Clear" : L"Hangar";

	auto* btn = AddObject<UIButton>(Layer::UI, Vec2{ 414, 319 }, Vec2{ 194, 32 }, btnLabel,
		[nextScene]()
		{
			GET_SINGLE(SceneManager)->LoadScene(nextScene);
		});
	btn->SetColors(RGB(23,106,89),RGB(36,138,118),Ui::edge);
	AddObject<UIButton>(Layer::UI,Vec2{214,319},Vec2{176,32},L"코어 도감 [Tab]",
		[](){GET_SINGLE(SceneManager)->LoadScene(L"Codex");});
}

void ResultScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::TAB))
		GET_SINGLE(SceneManager)->LoadScene(L"Codex");
	else if (GET_KEYDOWN(Key::ENTER) || GET_KEYDOWN(Key::SPACE))
	{
		const RunReport& rep = m_session.GetLastReport();
		GET_SINGLE(SceneManager)->LoadScene(rep.completedCollection ? L"Clear" : L"Hangar");
	}
}

void ResultScene::OnRender(HDC dc)
{
	using namespace Ui;
	const auto& rep=m_session.GetLastReport();
	Text(dc,320,24,520,std::format(L"탐사 결산     /     제 {}회",m_session.GetProgression().totalRuns),dim,11);
	Box(dc,102,42,436,1,edge);
	if(rep.newRecord) Text(dc,320,62,400,L"NEW RECORD",gold,14);
	else Text(dc,320,62,400,L"최대 깊이",dim);
	const auto depth=int(std::lround(rep.maxDistance));
	Text(dc,320,98,440,std::format(L"{} m",depth),light,42);
	Text(dc,320,134,400,rep.newRecord?L"최대 깊이 신기록":std::format(L"최고 기록  {} m",m_session.GetProgression().bestDepth),rep.newRecord?gold:dim,11);
	Box(dc,102,154,436,62,slate);
	for(int i=0;i<3;++i)
	{
		const int x=175+i*145;
		if(i) Box(dc,x-73,165,1,40,edge);
		Resource(dc,x-25,172,i);
		Text(dc,x+15,172,64,resources[i],dim,11);
		Text(dc,x,197,140,std::format(L"+{}",rep.earned[i]),colors[i],17);
	}
	const int count=std::popcount(rep.newCores);
	if(count)
	{
		int n=0;
		for(int k=0;k<24 && n<5;++k)
			if(rep.newCores&(1u<<k)) CoreIcon(dc,239-13*std::min(count,5)+26*n++,241,k,10);
		Text(dc,382,241,160,rep.completedCollection?L"코어 24종 수집 완료":std::format(L"새 코어 {}종 해금",count),mint);
	}
	else Text(dc,320,241,430,L"이번 탐사에서 새로 발견한 코어가 없습니다",dim,11,DT_CENTER,false);
	Box(dc,102,261,436,1,edge);
	Text(dc,320,279,478,std::format(L"파괴한 광물  {}개       /       최장 연쇄  {}회",rep.mineralsBroken,rep.maxChainDepth),dim,11,DT_CENTER,false);
}
