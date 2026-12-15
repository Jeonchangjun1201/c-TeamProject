#pragma once
#include "Object.h"
<<<<<<< Updated upstream
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/HitResolver.h"
#include "Game/World/ComboOverdrive.h"
#include "Game/World/FollowCamera.h"
#include "Game/World/FuelTank.h"
=======

class HitResolver;
>>>>>>> Stashed changes

// HitResolver를 매 프레임 돌리는 얇은 드라이버
class RunDriver final : public Object
{
public:
<<<<<<< Updated upstream
	RunDriver(
		HitResolver& resolver,
		FuelTank& fuel,
		ComboOverdrive& overdrive,
		FollowCamera& camera,
		const IStatReader& stats,
		std::function<Vec2()> getTargetPos,
		std::function<Vec2()> getLookDir,
		int maxHitsPerFrame = 256);
=======
	explicit RunDriver(HitResolver& resolver);
>>>>>>> Stashed changes

	void FixedUpdate(float dt) override;

private:
	HitResolver& m_resolver;
<<<<<<< Updated upstream
	FuelTank& m_fuel;
	ComboOverdrive& m_overdrive;
	FollowCamera& m_camera;
	const IStatReader& m_stats;
	std::function<Vec2()> m_getTargetPos;
	std::function<Vec2()> m_getLookDir;
	int m_maxHitsPerFrame = 256;
=======
>>>>>>> Stashed changes
};
