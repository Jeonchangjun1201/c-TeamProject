#pragma once
#include <functional>
#include "Object.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/HitResolver.h"
#include "Game/World/ComboOverdrive.h"
#include "Game/World/FollowCamera.h"
#include "Game/World/FuelTank.h"

class RunDriver final : public Object
{
public:
	RunDriver(
		HitResolver& resolver,
		FuelTank& fuel,
		ComboOverdrive& overdrive,
		FollowCamera& camera,
		const IStatReader& stats,
		std::function<Vec2()> getTargetPos,
		std::function<Vec2()> getLookDir,
		int maxHitsPerFrame = 256);

	void FixedUpdate(float dt) override;

private:
	HitResolver& m_resolver;
	FuelTank& m_fuel;
	ComboOverdrive& m_overdrive;
	FollowCamera& m_camera;
	const IStatReader& m_stats;
	std::function<Vec2()> m_getTargetPos;
	std::function<Vec2()> m_getLookDir;
	int m_maxHitsPerFrame = 256;
};
