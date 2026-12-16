#include "pch.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"
#include "Game/Presentation/UI/Interface.h"
#include "Game/Presentation/UI/SkillPages.h"
#include "Game/Domain/StatBuilder.h"
#include "Game/Domain/BladeStats.h"

using namespace Ui;
using namespace SkillPages;

SkillTreeView::SkillTreeView(const UpgradeTree& tree,const IWallet& wallet,uint32_t cores)
	: m_tree(tree),m_wallet(wallet),m_cores(cores) {}

void SkillTreeView::ShowPage(int page)
{
	m_page=page;
	for(auto* node:m_nodes) node->SetActive(false);
	for(auto cell:Page(page))
	{
		auto* node=m_nodes[static_cast<size_t>(cell.id)];
		node->SetPos({float(X(cell)),float(Y(cell))});
		node->SetActive(true);
	}
	m_focusedId=page==0?Id::DrillPower:page==1?Id::AreaBlast:Id::DroneBay;
}

const UpgradeNodeView* SkillTreeView::FindHovered() const
{
	for(auto* node:m_nodes)
		if(node->IsActive() && node->HitTest(Input::GetMousePos())) return node;
	return nullptr;
}

void SkillTreeView::Update()
{
	if(const auto* node=FindHovered()) m_focusedId=node->GetUpgradeId();
}

void SkillTreeView::RenderConnections(HDC dc) const
{
	for(const auto cell:Page(m_page))
	{
		const auto& def=GetUpgradeDef(cell.id);
		const int x=X(cell),y=Y(cell);
		const bool focus=cell.id==m_focusedId;
		for(int parent:def.parents)
		{
			if(parent<0) continue;
			for(const auto start:Page(m_page))
			{
				if(int(start.id)!=parent) continue;
				const int sx=X(start),sy=Y(start);
				const COLORREF c=focus||start.id==m_focusedId?gold:m_tree.GetLevel(start.id)>0?mint:RGB(72,94,119);
				const int d=y>sy?1:-1;
				if(sx==x)
				{
					Box(dc,x-32,std::min(y,sy),1,std::abs(y-sy),c);
					Box(dc,x-32,sy,32,1,c); Box(dc,x-32,y,32,1,c);
					continue;
				}
				const bool outer=std::abs(y-sy)>45;
				const int bend=sx+(outer?29:35);
				const int offset=sy==y?0:d*(outer?10:5);
				Box(dc,sx,sy+offset,bend-sx,1,c);
				if(sy!=y) Box(dc,bend,std::min(sy+offset,y),1,std::abs(y-sy-offset)+1,c);
				Box(dc,bend,y,x-bend,1,c);
				Poly(dc,{{x-20,y-3},{x-16,y},{x-20,y+3}},c);
			}
		}
		Text(dc,x,y+22,66,def.name,focus?gold:m_tree.IsUnlocked(cell.id)?light:dim,10,DT_CENTER,focus);
	}
}

namespace
{
	constexpr const wchar_t* statNames[] = {
		L"공격력",L"초당 채굴",L"이동 속도",L"사거리",L"치명타 확률",L"치명타 피해",
		L"충격파 반경",L"충격파 피해",L"연쇄 대상",L"연쇄 거리",L"연쇄 유지율",
		L"드론 수",L"드론 피해",L"드론 속도",L"최대 연료",L"자원 획득량",L"연료 효율",
		L"내압 저항",L"연료 회수",L"희귀도",L"돌진 대기",L"과부하",L"연속 채굴",
		L"추가 수정",L"추가 조각",L"칼날 수",L"드릴 수"
	};
	static_assert(std::size(statNames)==ToIndex(StatId::Count));
	std::wstring StatText(float n)
	{
		auto s=std::format(L"{:.2f}",n);
		while(s.back()==L'0') s.pop_back();
		if(s.back()==L'.') s.pop_back();
		return s;
	}
	std::wstring Value(StatId id,float n)
	{
		switch(id)
		{
		case StatId::FuelRefill: case StatId::FuelCapacity: return StatText(n)+L"초";
		case StatId::ChainCount: case StatId::OrbitBladeCount: case StatId::RicochetCount: return StatText(n)+L"개";
		case StatId::DroneCount:return StatText(n)+L"대";
		case StatId::FireRate:return StatText(n)+L"회";
		case StatId::CritMultiplier: case StatId::CritChance: case StatId::DroneDamageRatio:
		case StatId::AreaDamageRatio: case StatId::PressureShield: case StatId::CrystalYield:
		case StatId::RewardMultiplier: case StatId::FuelEfficiency: return StatText(100*n)+L"%";
		default:return StatText(n);
		}
	}
}

void SkillTreeView::RenderInfoPanel(HDC dc) const
{
	const auto& def=GetUpgradeDef(m_focusedId);
	auto levels=m_tree.Levels();
	const auto level=m_tree.GetLevel(def.id);
	const bool maxed=m_tree.IsMaxed(def.id);
	const auto current=StatBuilder::Build(levels,m_cores);
	if(!maxed) ++levels[size_t(def.id)];
	const auto after=StatBuilder::Build(levels,m_cores);
	Box(dc,412,90,216,220,slate);
	Text(dc,494,108,140,def.name,light,15,DT_LEFT);
	Text(dc,581,108,70,std::format(L"Lv. {} / {}",level,def.maxLevel),mint,11,DT_RIGHT);
	auto prev=::SelectObject(dc,Font(11,false));
	auto description=std::wstring(def.desc);
	if(def.id==Id::OrbitBlades)
		description=std::format(L"칼날 {}개가 기체 주위를 돌며 닿는 광물을 베어냅니다.",std::max(1,level));
	Utils::DrawTextColorBox(dc,{520,145},{192,46},description,light,DT_LEFT|DT_TOP|DT_WORDBREAK|DT_NOFULLWIDTHCHARBREAK);
	::SelectObject(dc,prev);
	Box(dc,424,169,192,1,edge);
	Text(dc,520,182,192,maxed?L"현재 능력치":L"현재   →   다음 단계",dim,10,DT_RIGHT,false);
	int y=202;
	auto row=[&](const wchar_t* name,std::wstring a,std::wstring b)
	{
		Text(dc,460,y,72,name,dim,11,DT_LEFT);
		Text(dc,555,y,122,maxed||a==b?a:a+L" → "+b,mint,11,DT_RIGHT);
		y+=20;
	};
	auto stat=[&](StatId id)
	{
		row(statNames[ToIndex(id)],Value(id,current.stats.Get(id)),Value(id,after.stats.Get(id)));
	};
	if(def.hasStat) stat(def.stat);
	if(def.hasStat2) stat(def.stat2);
	if(def.id==Id::OrbitBlades)
	{
		auto speed=[](int n){return n?std::format(L"{:.2f}배",BladeStats::Degrees(n)/300.f):L"–";};
		auto hit=[](const BuiltStats& b){return b.stats.Get(StatId::OrbitBladeCount)>0?StatText(BladeStats::Damage(b.stats.Get(StatId::Damage))):L"–";};
		row(L"회전 속도",speed(level),speed(std::min(level+1,def.maxLevel)));
		row(L"타격 피해",hit(current),hit(after));
	}
	else if(def.id==Id::ResonanceAmp)
	{
		row(L"폭발 반경",level?L"82":L"54",L"82");
		row(L"피해 배율",level?L"1.65배":L"1.15배",L"1.65배");
	}
	else if(def.unlocksFeature)
		row(L"기능",level?L"사용 중":L"잠김",L"사용 중");
	else if(def.id==Id::RicochetDrill)
	{
		auto hits=[](int n){return n?std::to_wstring(n+3)+L"회":L"–";};
		row(L"최대 타격",hits(level),hits(std::min(def.maxLevel,level+1)));
	}
	Box(dc,424,260,192,1,edge);
	if(maxed) Text(dc,520,283,192,L"최대 레벨",gold);
	else
	{
		const int currency=int(def.currency);
		Resource(dc,436,277,currency);
		Text(dc,530,277,162,std::format(L"{}  {}개",resources[currency],m_tree.GetNextCost(def.id)),
			m_tree.CanBuy(def.id,m_wallet)?gold:dim,12,DT_LEFT);
		std::wstring hint=m_tree.CanBuy(def.id,m_wallet)?L"노드 클릭으로 강화":L"자원이 부족합니다";
		if(!m_tree.IsUnlocked(def.id))
			hint=def.hub?L"연료통·관통 광선·번개 드론 중 하나 필요":
				std::format(L"{} 1레벨 필요",UPGRADE_TABLE[def.parents[0]].name);
		Text(dc,520,297,210,hint,dim,10,DT_CENTER,false);
	}
}

void SkillTreeView::RenderWallet(HDC dc) const
{
	Box(dc,412,9,216,76,slate);
	for(int i=0;i<3;++i)
	{
		const int y=23+i*24;
		Resource(dc,435,y,i);
		Text(dc,487,y,74,resources[i],dim,11,DT_LEFT);
		Text(dc,562,y,104,std::to_wstring(m_wallet.Get(static_cast<Currency>(i))),colors[i],12,DT_RIGHT);
	}
}

void SkillTreeView::Render(HDC dc)
{
	Box(dc,14+m_page*130,33,124,2,mint);
	RenderConnections(dc);
	RenderInfoPanel(dc);
	RenderWallet(dc);
}
