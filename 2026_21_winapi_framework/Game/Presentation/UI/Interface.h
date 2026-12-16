#pragma once
#include "Game/Data/RarityTable.h"
#include "Game/Domain/CoreCollection.h"
#include "Utils.h"

namespace Ui
{
	constexpr COLORREF bg=RGB(12,16,26), slate=RGB(23,32,47), edge=RGB(52,70,91);
	constexpr COLORREF light=RGB(239,246,255), dim=RGB(168,187,209), mint=RGB(92,237,199);
	constexpr COLORREF gold=RGB(255,207,108), blue=RGB(114,201,255), coral=RGB(255,131,117);
	constexpr COLORREF colors[]={gold,blue,coral};
	constexpr const wchar_t* resources[]={L"광석",L"수정",L"코어 조각"};
	inline HFONT Font(int size=12,bool bold=true)
	{
		struct Cache
		{
			HFONT handles[2][64]{};
			~Cache(){for(auto& row:handles) for(auto f:row) if(f) ::DeleteObject(f);}
		};
		static Cache cache;
		size=std::clamp(size,8,63);
		auto& f=cache.handles[bold][size];
		if(!f) f=::CreateFontW(-size,0,0,0,bold?FW_BOLD:FW_NORMAL,0,0,0,HANGEUL_CHARSET,
			OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,L"돋움");
		return f;
	}
	inline void Text(HDC dc,int x,int y,int width,const std::wstring& str,COLORREF c=light,int size=12,
		UINT align=DT_CENTER,bool bold=true)
	{
		auto prev=::SelectObject(dc,Font(size,bold));
		RECT rect{x-width/2,y-size,x-width/2+width,y+size};
		::SetBkMode(dc,TRANSPARENT);
		::SetTextColor(dc,c);
		::DrawTextW(dc,str.c_str(),-1,&rect,align|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX);
		::SelectObject(dc,prev);
	}
	inline void Box(HDC dc,int x,int y,int w,int h,COLORREF color)
	{
		RECT r{x,y,x+w,y+h};
		::SetDCBrushColor(dc,color);
		::FillRect(dc,&r,(HBRUSH)::GetStockObject(DC_BRUSH));
	}
	inline void Poly(HDC dc,std::initializer_list<POINT> pts,COLORREF color)
	{
		auto pen=::SelectObject(dc,::GetStockObject(NULL_PEN));
		auto brush=::SelectObject(dc,::GetStockObject(DC_BRUSH));
		::SetDCBrushColor(dc,color);
		::Polygon(dc,pts.begin(),int(pts.size()));
		::SelectObject(dc,brush);
		::SelectObject(dc,pen);
	}
	inline void Resource(HDC dc,int x,int y,int id)
	{
		if(id==0)
		{
			Poly(dc,{{x-8,y+3},{x-5,y-5},{x+2,y-7},{x+8,y},{x+5,y+6},{x-5,y+6}},RGB(185,113,45));
			Poly(dc,{{x-8,y+3},{x-5,y-5},{x+2,y-7},{x+1,y},{x-4,y+2}},gold);
			Poly(dc,{{x+2,y-7},{x+8,y},{x+1,y}},RGB(255,237,164));
		}
		else if(id==1)
		{
			Poly(dc,{{x,y-9},{x+6,y-3},{x+4,y+5},{x,y+9},{x-6,y+2},{x-5,y-4}},RGB(58,136,234));
			Poly(dc,{{x,y-9},{x+1,y+5},{x-6,y+2},{x-5,y-4}},blue);
			Poly(dc,{{x,y-9},{x+6,y-3},{x+1,y}},light);
		}
		else
		{
			Poly(dc,{{x-8,y+4},{x-6,y-6},{x+4,y-8},{x,y-1}},coral);
			Poly(dc,{{x-6,y+7},{x+3,y-2},{x+8,y-3},{x+5,y+6}},RGB(222,77,92));
			Poly(dc,{{x+1,y-1},{x+7,y-8},{x+8,y-5}},RGB(255,211,175));
		}
	}
	inline COLORREF Grade(int tier)
	{
		const auto& g=RARITY_TABLE[tier];
		return RGB(g.r,g.g,g.b);
	}
	inline void CoreIcon(HDC dc,int x,int y,int index,int r,bool owned=true)
	{
		const auto c=owned?Grade(index/4):edge;
		const COLORREF shadow=RGB(GetRValue(c)/3,GetGValue(c)/3,GetBValue(c)/3);
		const auto brush=::SelectObject(dc,::GetStockObject(DC_BRUSH));
		const auto pen=::SelectObject(dc,::GetStockObject(NULL_PEN));
		auto disc=[&](int u,int v,int s,COLORREF tint)
		{
			::SetDCBrushColor(dc,tint);
			::Ellipse(dc,u-s,v-s,u+s,v+s);
		};
		disc(x,y,r,c);
		disc(x,y,r-1,shadow);
		const int a=r*2/3;
		switch(index%4)
		{
		case 0:
			Poly(dc,{{x-a,y-a},{x+a,y-a},{x,y+a}},c);
			Box(dc,x-a,y-1,2*a,2,shadow);
			break;
		case 1:
			disc(x,y,a,c); disc(x,y,a-2,shadow);disc(x+a,y,2,c);break;
		case 2:
			Poly(dc,{{x+2,y-a},{x-a,y+1},{x,y+1},{x-2,y+a},{x+a,y-1},{x,y-1}},c);break;
		case 3:
			disc(x,y-a/2,a/2,c);disc(x-a/2,y+a/3,a/2,c);disc(x+a/2,y+a/3,a/2,c);break;
		}
		::SelectObject(dc,brush);
		::SelectObject(dc,pen);
	}
}
