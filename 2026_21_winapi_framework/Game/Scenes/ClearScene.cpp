#include "pch.h"
#include "Game/Scenes/ClearScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/UI/Interface.h"
#include "Game/Presentation/UI/UIButton.h"

ClearScene::ClearScene(GameSession& session,bool codex):m_session(session),m_codex(codex){}

void ClearScene::Init()
{
	AddObject<Backdrop>(Layer::BackGround,Ui::bg,false);
	auto* btn=AddObject<UIButton>(Layer::UI,Vec2{320,322},Vec2{202,30},L"격납고로 [Enter]",
		[](){GET_SINGLE(SceneManager)->LoadScene(L"Hangar");});
	btn->SetColors(RGB(23,106,89),RGB(36,138,118),Ui::edge);
}

void ClearScene::OnUpdate()
{
	if(GET_KEYDOWN(Key::ENTER)||GET_KEYDOWN(Key::ESC)||GET_KEYDOWN(Key::TAB))
		GET_SINGLE(SceneManager)->LoadScene(L"Hangar");
}

void ClearScene::OnRender(HDC dc)
{
	using namespace Ui;
	const auto& prog=m_session.GetProgression();
	const auto mask=prog.coreMask;
	const auto recent=m_session.GetLastReport().newCores;
	Text(dc,120,23,200,m_codex?L"코어 도감":L"전종 수집 완료",light,18,DT_LEFT);
	Text(dc,310,23,100,std::format(L"{} / 24",std::popcount(mask)),mint,17);
	Text(dc,490,23,260,std::format(L"탐사 {}회    최고 {} m",prog.totalRuns,prog.bestDepth),dim,12,DT_RIGHT);
	Box(dc,20,43,600,1,edge);
	Text(dc,59,59,78,L"계열",dim,10);
	for(int t=0;t<6;++t) Text(dc,132+t*52,59,50,RARITY_TABLE[t].name,Grade(t),11);
	Text(dc,510,59,210,L"6종 완성 보너스",dim,11);
	const wchar_t* bonus[]={L"공격력 +5%",L"채굴 속도 +10%",L"사거리 +12",L"획득량 +10%"};
	for(int f=0;f<4;++f)
	{
		const int y=95+f*44;
		const int count=std::popcount(mask&CoreCollection::Family(f));
		const bool full=CoreCollection::Complete(mask,f);
		Box(dc,20,y-20,600,40,full?RGB(18,53,56):slate);
		Text(dc,59,y,72,CoreCollection::Names[f],full?mint:light);
		for(int t=0;t<6;++t)
		{
			const auto bit=CoreCollection::Bit(t,f);
			const int x=132+t*52;
			const bool owned=(mask&bit)!=0;
			const bool justFound=(recent&bit)!=0;
			if(justFound)
			{
				// Same silhouette as the core, gold outline — not a floating square marker
				CoreIcon(dc,x,y,t*4+f,16,true,true);
				CoreIcon(dc,x,y,t*4+f,14,true,false);
			}
			else
				CoreIcon(dc,x,y,t*4+f,13,owned);
		}
		Box(dc,420,y-12,1,24,edge);
		Text(dc,497,y,122,bonus[f],full?mint:dim,11);
		Text(dc,582,y,64,full?L"적용 중":std::format(L"{} / 6",count),full?mint:dim,11);
	}
	Text(dc,320,271,610,L"밝게 표시된 코어는 이번 탐사에서 새로 찾은 것입니다. 완성 보너스는 다음 탐사부터 적용됩니다.",dim,11,DT_CENTER,false);
	Text(dc,320,348,610,L"게임을 종료하면 수집 기록과 강화가 초기화됩니다.",dim,10,DT_CENTER,false);
}
