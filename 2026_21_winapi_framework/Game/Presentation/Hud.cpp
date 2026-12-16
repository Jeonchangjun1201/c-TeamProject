#include "pch.h"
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
	constexpr COLORREF panel = RGB(16,25,40), line = RGB(48,66,91), white = RGB(239,244,255);
	constexpr COLORREF mint = RGB(81,241,204), gold = RGB(255,205,109), muted = RGB(166,182,204);
	constexpr COLORREF blue = RGB(116,207,255), coral = RGB(255,134,132);
	constexpr int top = 39, bottom = WINDOW_HEIGHT - 35;

	void Bar(HDC dc, int x, int y, int w, int h, COLORREF color)
	{
		RECT rect{ x,y,x+w,y+h };
		::SetDCBrushColor(dc, color);
		::FillRect(dc, &rect, (HBRUSH)::GetStockObject(DC_BRUSH));
	}

	void TextAt(HDC dc, float x, float y, float w, const std::wstring& text, COLORREF color)
	{
		Utils::DrawTextColorBox(dc, {x,y}, {w,22.f}, text, color);
	}

	void Resource(HDC dc, int x, int64_t amount, COLORREF color)
	{
		POINT diamond[] = {{x,13},{x+6,19},{x,25},{x-6,19}};
		::SetDCBrushColor(dc,color);
		::Polygon(dc,diamond,4);
		const auto value = amount >= 1000000 ? std::format(L"{:.1f}M", amount / 1.e6)
			: amount >= 10000 ? std::format(L"{:.1f}k", amount / 1.e3) : std::to_wstring(amount);
		TextAt(dc, float(x+31), 19, 46, value, white);
	}
}

void Hud::Render(HDC hdc)
{
	const int saved = ::SaveDC(hdc);
	const Vec2 pos = m_getPlayerPos ? m_getPlayerPos() : Vec2{};
	::SelectObject(hdc,::GetStockObject(NULL_PEN));
	::SelectObject(hdc,::GetStockObject(DC_BRUSH));
	Bar(hdc,0,0,WINDOW_WIDTH,top,panel);
	Bar(hdc,0,top-1,WINDOW_WIDTH,1,line);
	const float depth = pos.Length();
	TextAt(hdc,30,19,60,GetDepthZoneName(depth),muted);
	TextAt(hdc,86,19,56,std::format(L"{:.0f}m",depth),white);
	TextAt(hdc,136,19,44,std::format(L"×{:.1f}",GetDepthRewardMultiplier(depth)),gold);

	const float fuel = m_fuel.GetRatio();
	const COLORREF fuelColor = fuel < 0.25f ? coral : mint;
	TextAt(hdc,184,19,40,L"연료",fuelColor);
	for (int i=0; i<18; ++i)
	{
		const int x = 207 + i*8;
		Bar(hdc,x,14,6,11,line);
		const int width = int(std::ceil(6.f * std::clamp(fuel*18-i,0.f,1.f)));
		if (width) Bar(hdc,x,14,width,11,fuelColor);
	}
	TextAt(hdc,384,19,64,std::format(L"{:.1f}초",m_fuel.GetRemaining()),fuel < 0.25f ? coral : white);
	Bar(hdc,426,8,1,23,line);
	Resource(hdc,445,m_ledger.GetEarned(Currency::Ore),gold);
	Resource(hdc,512,m_ledger.GetEarned(Currency::Crystal),blue);
	Resource(hdc,579,m_ledger.GetEarned(Currency::CoreShard),coral);

	const auto& cores = m_ledger.cores;
	const auto mask = cores.known | cores.found;
	Bar(hdc,0,bottom,WINDOW_WIDTH,35,panel);
	Bar(hdc,0,bottom,WINDOW_WIDTH,1,line);
	const float y = bottom+17.f;
	TextAt(hdc,42,y,80,L"코어 도감",muted);
	TextAt(hdc,108,y,64,std::format(L"{} / 24",std::popcount(mask)),white);
	const bool boost = m_overdrive.IsOverdrive();
	TextAt(hdc,229,y,120,std::format(L"{} {}",m_overdrive.GetCombo(),boost ? L"연속 · 과부하" : L"연속 채굴"),gold);
	Bar(hdc,292,bottom+15,98,5,line);
	Bar(hdc,292,bottom+15,int(98*m_overdrive.GetHeat()),5,gold);
	const float dash = m_getDashRatio ? m_getDashRatio() : 1.f;
	TextAt(hdc,490,y,57,L"우클릭",muted);
	TextAt(hdc,575,y,120,dash >= 0.99f ? L"돌진 준비 완료" : std::format(L"돌진 충전 {:.0f}%",dash*100),mint);

	if (m_ledger.lastDiscovery && m_ledger.GetElapsed() < m_ledger.discoveryUntil)
	{
		const size_t index = std::countr_zero(m_ledger.lastDiscovery);
		const size_t tier = index / CoreCollection::Names.size();
		const auto& grade = RARITY_TABLE[tier];
		const int count = std::popcount(mask & (15u * CoreCollection::Bit(tier,0)));
		Bar(hdc,182,45,276,27,panel);
		TextAt(hdc,320,58,274,std::format(L"{} {} 코어 획득    {} / 4{}",
			grade.name,CoreCollection::Names[index % CoreCollection::Names.size()],count,
			count == 4 ? L"  수집 완료" : L""),RGB(grade.r,grade.g,grade.b));
	}
	::RestoreDC(hdc,saved);
}
