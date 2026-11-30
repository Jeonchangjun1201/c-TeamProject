#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include "Defines.h"
#include "Vec2.h"
#include "Game/Data/UpgradeTable.h"

struct SkillNodeBounds
{
	Vec2 pos{};
	float radius = 0.f;
};

namespace SkillTreeLayout
{
	inline Vec2 Anchor()
	{
		return { SKILL_TREE_ANCHOR_X, SKILL_TREE_ANCHOR_Y };
	}

	inline Vec2 NodePos(const UpgradeDef& def)
	{
		if (def.orbitRadius <= 0.f)
			return Anchor();
		return Anchor() + Vec2::FromAngle(DegToRad(def.angleDeg)) * def.orbitRadius;
	}

	inline std::array<SkillNodeBounds, UPGRADE_COUNT> CollectNodes()
	{
		std::array<SkillNodeBounds, UPGRADE_COUNT> nodes{};
		for (size_t i = 0; i < UPGRADE_COUNT; ++i)
		{
			const UpgradeDef& def = UPGRADE_TABLE[i];
			nodes[i] = SkillNodeBounds{ NodePos(def), def.nodeRadius };
		}
		return nodes;
	}

	inline bool RectHitsCircle(Vec2 rectCenter, Vec2 rectSize, Vec2 circle, float radius)
	{
		const float halfW = rectSize.x * 0.5f;
		const float halfH = rectSize.y * 0.5f;
		const float nearestX = std::clamp(circle.x, rectCenter.x - halfW, rectCenter.x + halfW);
		const float nearestY = std::clamp(circle.y, rectCenter.y - halfH, rectCenter.y + halfH);
		const float dx = circle.x - nearestX;
		const float dy = circle.y - nearestY;
		return (dx * dx + dy * dy) <= (radius * radius);
	}

	inline bool RectHitsRect(Vec2 aCenter, Vec2 aSize, Vec2 bCenter, Vec2 bSize)
	{
		return std::fabs(aCenter.x - bCenter.x) * 2.f < (aSize.x + bSize.x)
			&& std::fabs(aCenter.y - bCenter.y) * 2.f < (aSize.y + bSize.y);
	}

	inline bool OverlapsNodes(Vec2 rectCenter, Vec2 rectSize, std::span<const SkillNodeBounds> nodes, float padding)
	{
		for (const SkillNodeBounds& node : nodes)
		{
			if (RectHitsCircle(rectCenter, rectSize, node.pos, node.radius + padding))
				return true;
		}
		return false;
	}

	inline Vec2 ClampInside(Vec2 center, Vec2 size, float margin)
	{
		const float halfW = size.x * 0.5f;
		const float halfH = size.y * 0.5f;
		const float minX = halfW + margin;
		const float maxX = static_cast<float>(WINDOW_WIDTH) - halfW - margin;
		const float minY = halfH + margin;
		const float maxY = static_cast<float>(WINDOW_HEIGHT) - halfH - margin;
		center.x = std::clamp(center.x, minX, std::max(minX, maxX));
		center.y = std::clamp(center.y, minY, std::max(minY, maxY));
		return center;
	}

	// Slide a label outward along a ray until it clears every node. Used for sector titles.
	inline Vec2 PlaceBeyondNodes(
		Vec2 origin,
		Vec2 dir,
		float minClearance,
		Vec2 boxSize,
		std::span<const SkillNodeBounds> nodes)
	{
		if (dir.LengthSquared() < 0.001f)
			dir = { 0.f, -1.f };
		else
			dir = dir.Normalized();

		const float extent = std::fabs(dir.x) * boxSize.x * 0.5f
			+ std::fabs(dir.y) * boxSize.y * 0.5f;

		Vec2 fallback = ClampInside(origin + dir * (minClearance + extent), boxSize, 4.f);
		for (float extra = 0.f; extra <= 120.f; extra += 4.f)
		{
			const Vec2 raw = origin + dir * (minClearance + extent + extra);
			const Vec2 pos = ClampInside(raw, boxSize, 4.f);
			if (extra > 0.f && (pos - raw).LengthSquared() > 1.f)
				break;
			if (!OverlapsNodes(pos, boxSize, nodes, 4.f))
				return pos;
			fallback = pos;
		}
		return fallback;
	}

	// Hover tooltip: prefer the empty side away from the Core, then try side slots.
	// New nodes are just more obstacles; callers pass CollectNodes().
	inline Vec2 PlaceTooltip(
		Vec2 nodePos,
		float nodeRadius,
		Vec2 boxSize,
		std::span<const SkillNodeBounds> nodes)
	{
		Vec2 outward = nodePos - Anchor();
		if (outward.LengthSquared() < 0.001f)
			outward = { 0.f, -1.f };
		else
			outward = outward.Normalized();

		const Vec2 side{ -outward.y, outward.x };
		const Vec2 candidates[] = {
			outward,
			(outward + side * 0.9f).Normalized(),
			(outward - side * 0.9f).Normalized(),
			side,
			-side,
			(side + outward * -0.45f).Normalized(),
			(-side + outward * -0.45f).Normalized(),
			-outward,
		};

		Vec2 best = nodePos;
		float bestScore = 1.0e9f;
		const Vec2 briefingCenter{ 112.f, 64.f };
		const Vec2 briefingSize{ 210.f, 110.f };
		const Vec2 bottomCenter{ SKILL_TREE_ANCHOR_X, 338.f };
		const Vec2 bottomSize{ static_cast<float>(WINDOW_WIDTH), 44.f };

		for (Vec2 dir : candidates)
		{
			if (dir.LengthSquared() < 0.001f)
				continue;
			dir = dir.Normalized();

			const float extent = std::fabs(dir.x) * boxSize.x * 0.5f
				+ std::fabs(dir.y) * boxSize.y * 0.5f;
			const Vec2 raw = nodePos + dir * (nodeRadius + 6.f + extent);
			const Vec2 pos = ClampInside(raw, boxSize, 4.f);

			float score = (pos - raw).Length() * 3.f;
			score += (1.f - dir.Dot(outward)) * 8.f;

			for (const SkillNodeBounds& node : nodes)
			{
				if (!RectHitsCircle(pos, boxSize, node.pos, node.radius + 3.f))
					continue;
				const float dist = std::max(1.f, (pos - node.pos).Length());
				score += 90.f + (node.radius + 28.f) * 40.f / dist;
			}

			if (RectHitsRect(pos, boxSize, briefingCenter, briefingSize))
				score += 140.f;
			if (RectHitsRect(pos, boxSize, bottomCenter, bottomSize))
				score += 110.f;

			if (score < bestScore)
			{
				bestScore = score;
				best = pos;
			}
		}
		return best;
	}
}
