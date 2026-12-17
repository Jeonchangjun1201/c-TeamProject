#pragma once
#include "Vec2.h"
#include "Game/Common/GameTypes.h"
#include "Game/Mining/HitQueue.h"
#include "Game/World/MineralField.h"

enum class DroneState : uint8_t
{
	Idle,
	Seek,
	Mine
};

class DroneBrain
{
public:
	void Tick(
		float dt,
		Vec2& pos,
		float speed,
		float mineRange,
		float fireRate,
		float damage,
		MineralHandle focusedCore,
		HitQueue& hitQueue,
		const MineralField& query);

	Vec2 GetBeamTarget() const { return m_beamTarget; }
	bool IsBeaming() const { return m_beamTimer > 0.f; }

private:
	DroneState m_state = DroneState::Idle;
	MineralHandle m_target{};
	MineralHandle m_focus{};
	Vec2 m_beamTarget{};
	float m_fireCooldown = 0.f;
	float m_beamTimer = 0.f;
};
