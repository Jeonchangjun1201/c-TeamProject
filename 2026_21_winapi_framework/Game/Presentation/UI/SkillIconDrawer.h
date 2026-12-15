#pragma once
#include "Vec2.h"
#include "Game/Data/UpgradeTable.h"

namespace SkillIconDrawer
{
	// Glyphs are authored at scale 1 to sit inside a 14px node.
	void Draw(HDC hdc, SkillIcon icon, Vec2 center, float scale, COLORREF color);
}
