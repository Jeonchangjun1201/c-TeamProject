#include "pch.h"
#include "Texture.h"
namespace Utils
{
	void DrawTexture(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size)
	{
		if (tex == nullptr)
			return;
		RECT rt = MakeRect(pos, size);
		::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
			tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(), RGB(255, 0, 255));
	}
	void DrawTextureRotated(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, float deg)
	{
		if (tex == nullptr)
			return;
		if (deg == 0.f)
		{
			DrawTexture(hdc, tex, pos, size);
			return;
		}
		float rad = DegToRad(deg);
		Vec2 halfSize = size / 2.f;
		Vec2 lt = pos + Vec2{ -halfSize.x, -halfSize.y }.Rotated(rad);
		Vec2 rt = pos + Vec2{ halfSize.x, -halfSize.y }.Rotated(rad);
		Vec2 lb = pos + Vec2{ -halfSize.x, halfSize.y }.Rotated(rad);

		POINT points[3] = { {(LONG)lt.x, (LONG)lt.y}, {(LONG)rt.x, (LONG)rt.y},{(LONG)lb.x, (LONG)lb.y} };

		if (points[0].y == points[1].y && points[0].x == points[2].x)
			points[2].x += 1;
		::PlgBlt(hdc, points, tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(),
			tex->GetMask(), 0, 0);
	}
}
