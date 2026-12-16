#include "pch.h"
#include "Game/Presentation/UI/Interface.h"
#include "Game/Data/RarityTable.h"
#include "Game/Presentation/Hud.h"
#include "Game/Data/DepthTable.h"

Hud::Hud(
	const FuelTank& fuel,
	const RunLedger& ledger,
	const ComboOverdrive& overdrive,
	std::function<Vec2()> getPlayerPos,
	std::function<float()> getDashRatio)
	: m_fuel(fuel)
	, m_ledger(ledger)
	, m_overdrive(overdrive)
	, m_getPlayerPos(std::move(getPlayerPos))
	, m_getDashRatio(std::move(getDashRatio))
{
	SetZOrder(10);
}

namespace
{
	void DrawDash(HDC dc,float ratio)
	{
		using namespace Ui;
		const int x=610,y=330;
		auto pen=::SelectObject(dc,::GetStockObject(NULL_PEN));
		auto brush=::SelectObject(dc,::GetStockObject(DC_BRUSH));
		::SetDCBrushColor(dc,edge);
		::Ellipse(dc,x-20,y-20,x+20,y+20);
		const bool ready=ratio>=0.999f;
		const auto c=ready?mint:blue;
		::SetDCBrushColor(dc,c);
		if (ready) ::Ellipse(dc,x-20,y-20,x+20,y+20);
		else if(ratio>0)
		{
			POINT arc[66]{{x,y}};
			const int steps=int(std::ceil(ratio*64));
			for(int i=0;i<=steps;++i)
			{
				const float a=2*PI*ratio*i/steps;
				arc[i+1]={x+LONG(std::round(20*std::sin(a))),y-LONG(std::round(20*std::cos(a)))};
			}
			::Polygon(dc,arc,steps+2);
		}
		::SetDCBrushColor(dc,bg);
		::Ellipse(dc,x-17,y-17,x+17,y+17);
		for(int i:{x-9,x-1})
			Poly(dc,{{i,y-7},{i+5,y-7},{i+10,y},{i+5,y+7},{i,y+7},{i+5,y}},ready?mint:dim);
		::SelectObject(dc,brush);
		::SelectObject(dc,pen);
	}

	void DrawZone(HDC dc,const RunLedger& ledger)
	{
		using namespace Ui;
		const float t=ledger.GetElapsed()-ledger.zoneStart;
		if(ledger.zone<0) return;
		if(!ledger.firstVisit)
		{
			if(t<1.25f)
			{
				const int w=int(126*std::clamp((1.25f-t)*5,0.f,1.f));
				Box(dc,12,43,126,23,bg);
				Box(dc,12,65,w,1,blue);
				Text(dc,75,54,126,std::format(L"{} 진입",ZoneName(ledger.zone)),blue,11);
			}
			return;
		}
		if(t>=2.15f) return;
		const float phase=std::clamp(std::min(t*5,(2.15f-t)*4),0.f,1.f);
		const int y=79-int(10*(1-phase)),w=int(45+73*phase);
		Box(dc,320-w,y-25,2*w,50,bg);
		for(int side:{-1,1})
		{
			Box(dc,320+side*w-1,y-25,2,50,gold);
			Box(dc,320+side*(w-12)-10,y-25,20,1,gold);
			Box(dc,320+side*(w-12)-10,y+24,20,1,gold);
			for(int i=0;i<9 && t<0.8f;++i)
			{
				const int px=320+side*int(w+5+t*(14+7*i));
				Box(dc,px,y+int((i-4)*(3+6*t)),t<0.4f?4:2,2,i%2?gold:mint);
			}
		}
		Text(dc,320,y-12,2*w,L"새 구역 발견",gold,11);
		Text(dc,320,y+8,2*w,ZoneName(ledger.zone),light,19);
	}
}

void Hud::Render(HDC dc)
{
	using namespace Ui;
	const int saved=::SaveDC(dc);
	const float depth=m_getPlayerPos?m_getPlayerPos().Length():0.f;
	Box(dc,0,0,640,34,bg);
	Box(dc,0,33,640,1,edge);
	Text(dc,39,17,74,m_ledger.zone<0?GetDepthZoneName(depth):ZoneName(m_ledger.zone),light);
	Text(dc,113,17,76,std::format(L"{:.0f}m",depth),dim);
	const float fuel=std::clamp(m_fuel.GetRatio(),0.f,1.f);
	const auto tint=fuel<0.25f?coral:mint;
	// Fuel can with a recessed window, hose and nozzle.
	Box(dc,208,10,10,14,tint); Box(dc,210,12,6,4,bg);
	Box(dc,206,23,14,2,tint); Box(dc,218,17,4,2,tint);
	Box(dc,221,12,2,7,tint); Box(dc,219,10,3,3,tint);
	Box(dc,231,13,185,8,edge);
	Box(dc,231,13,int(185*fuel),8,tint);
	for(int i=1;i<10;++i) Box(dc,231+185*i/10,13,1,8,bg);
	DrawZone(dc,m_ledger);
	DrawDash(dc,m_getDashRatio?m_getDashRatio():1.f);
	const float now=m_ledger.GetElapsed();
	const float age=now-m_ledger.lastKill;
	const int combo=m_overdrive.GetCombo();
	if(combo>0 && age<ComboOverdrive::COMBO_TIMEOUT)
	{
		const float pop=std::max(0.f,1.f-age*5);
		const int size=15+int(5*pop);
		const auto color=m_overdrive.IsOverdrive()?mint:gold;
		const auto text=std::format(L"{}X Combo!",combo);
		const int y=64-int(4*pop);
		Text(dc,550,y+1,160,text,bg,size,DT_RIGHT);
		Text(dc,549,y,160,text,color,size,DT_RIGHT);
		Box(dc,542,80,85,3,edge);
		Box(dc,542,80,int(85*m_overdrive.GetHeat()),3,color);
	}
	if(m_ledger.lastDiscovery && now<m_ledger.discoveryUntil)
	{
		const int index=std::countr_zero(m_ledger.lastDiscovery);
		const float left=m_ledger.discoveryUntil-now;
		const int x=12-int(35*std::max(0.f,1.f-std::min(left,2.f-left)*6));
		Box(dc,x,302,211,46,bg);
		Box(dc,x,302,3,46,Grade(index/4));
		CoreIcon(dc,x+27,325,index,15+int(4*std::max(0.f,left-1.4f)));
		const auto& grade=RARITY_TABLE[index/4];
		Text(dc,x+126,316,154,std::format(L"{} {} 코어 해금",grade.name,CoreCollection::Names[index%4]),light,12,DT_LEFT);
		const auto mask=m_ledger.cores.known|m_ledger.cores.found;
		Text(dc,x+126,335,154,CoreCollection::Complete(mask,index%4)?L"계열 완성 · 보너스 획득":L"도감에 새로 등록했습니다",mint,10,DT_LEFT);
	}
	::RestoreDC(dc,saved);
}
