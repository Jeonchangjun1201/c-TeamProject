#pragma once
#include "Vec2.h"
#include "Game/Data/UpgradeTable.h"

namespace SkillTreeLayout
{
	inline Vec2 Anchor()
	{
		return { SKILL_TREE_ANCHOR_X, SKILL_TREE_ANCHOR_Y };
	}

	inline Vec2 NodePos(const UpgradeDef& def)
	{
		return Anchor() + Vec2::FromAngle(DegToRad(def.angleDeg)) * def.orbitRadius;
	}
}
