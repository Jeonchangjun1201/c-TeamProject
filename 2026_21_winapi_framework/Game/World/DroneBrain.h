#pragma once
#include "Vec2.h"
#include "Game/Common/GameTypes.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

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
		IHitQueue& hitQueue,
		const IMineralQuery& query);

	DroneState GetState() const { return m_state; }
	Vec2 GetBeamTarget() const { return m_beamTarget; }
	bool IsBeaming() const { return m_beamTimer > 0.f; }

private:
	DroneState m_state = DroneState::Idle;
	MineralHandle m_target{};
	Vec2 m_beamTarget{};
	float m_fireCooldown = 0.f;
	float m_beamTimer = 0.f;
};
