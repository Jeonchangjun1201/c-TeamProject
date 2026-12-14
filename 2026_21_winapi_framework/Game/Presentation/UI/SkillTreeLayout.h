#pragma once
#include "Vec2.h"
#include "Game/Data/UpgradeTable.h"

namespace SkillTreeLayout
{
	inline Vec2 Anchor()
	{
		return { SKILL_TREE_ANCHOR_X, SKILL_TREE_ANCHOR_Y };
	}

	// 노드 위치 = 중심점 + (각도 방향 단위벡터 × 궤도 반지름)
	inline Vec2 NodePos(const UpgradeDef& def)
	{
		return Anchor() + Vec2::FromAngle(DegToRad(def.angleDeg)) * def.orbitRadius; //(cos(θ), sin(θ)) 로 들어가는데 sin / cos가 라디안만 받아서 degtorad를 함.
	}
}
