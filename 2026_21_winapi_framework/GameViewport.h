#pragma once
#include "Defines.h"
#include <algorithm>
#include <cmath>

struct GameViewport
{
	int x, y, width, height;

	static GameViewport Fit(int w, int h)
	{
		if (w <= 0 || h <= 0) return {};
		const double scale = std::min(double(w) / WINDOW_WIDTH, double(h) / WINDOW_HEIGHT);
		const int width = std::max(1, int(std::round(WINDOW_WIDTH * scale)));
		const int height = std::max(1, int(std::round(WINDOW_HEIGHT * scale)));
		return {(w-width)/2, (h-height)/2, width, height};
	}

	float GameX(int px) const { return width ? float(px-x)*WINDOW_WIDTH/width : -1.f; }
	float GameY(int py) const { return height ? float(py-y)*WINDOW_HEIGHT/height : -1.f; }

	void Present(HDC dst, HDC src, int w, int h, float shakeX, float shakeY) const
	{
		if (!width || !height) return;
		const int dx = int(std::round(shakeX * width / WINDOW_WIDTH));
		const int dy = int(std::round(shakeY * height / WINDOW_HEIGHT));
		const int saved = ::SaveDC(dst);
		if (!saved) return;
		::IntersectClipRect(dst, x, y, x+width, y+height);
		constexpr int sw = WINDOW_WIDTH * SCALE, sh = WINDOW_HEIGHT * SCALE;
		if (width == sw && height == sh)
			::BitBlt(dst, x+dx, y+dy, width, height, src, 0, 0, SRCCOPY);
		else
			::StretchBlt(dst, x+dx, y+dy, width, height, src, 0, 0, sw, sh, SRCCOPY);
		::RestoreDC(dst, saved);

		// Clear only the margins and strips exposed by screen shake.
		const int left = x + std::max(0, dx), top = y + std::max(0, dy);
		const int right = x + width + std::min(0, dx), bottom = y + height + std::min(0, dy);
		if (left > 0) ::PatBlt(dst, 0, 0, left, h, BLACKNESS);
		if (right < w) ::PatBlt(dst, right, 0, w-right, h, BLACKNESS);
		if (top > 0) ::PatBlt(dst, 0, 0, w, top, BLACKNESS);
		if (bottom < h) ::PatBlt(dst, 0, bottom, w, h-bottom, BLACKNESS);
	}
};
