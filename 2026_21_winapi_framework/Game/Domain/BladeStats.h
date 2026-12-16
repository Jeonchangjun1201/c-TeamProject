#pragma once
namespace BladeStats
{
	constexpr float Degrees(int count) { return 300.f + 18.f * count; }
	constexpr float Damage(float base) { return base * 0.48f; }
}
