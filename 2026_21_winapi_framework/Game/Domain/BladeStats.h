#pragma once
namespace BladeStats
{
	constexpr float HitInterval = 0.9f;
	constexpr float InnerReach = 10.f;
	constexpr float Width = 15.f;
	constexpr float Reach(int level) { return 88.f + 8.f * level; }
	constexpr bool SweepsBothSides(int level) { return level >= 3; }
	constexpr float Damage(float base) { return base * 1.10f; }
}
