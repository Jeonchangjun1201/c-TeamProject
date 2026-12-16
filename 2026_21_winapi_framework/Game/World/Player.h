#pragma once
#include <random>
#include "Object.h"
#include "Game/Mining/Effects/LaserEmitter.h"

class MineralField;
class FollowCamera;
class FeatureSet;
class HitQueue;
class StatSheet;
class Rigidbody;

class Player final : public Object
{
public:
	Player(
		const StatSheet& stats,
		const FeatureSet& features,
		HitQueue& hitQueue,
		const MineralField& query,
		const FollowCamera& camera);
	~Player() override;

	void Update() override;
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	void TryFire();
	void TickContactDrill(float dt);

private:
	const StatSheet& m_stats;
	const FeatureSet& m_features;
	HitQueue& m_hitQueue;
	const MineralField& m_query;
	const FollowCamera& m_camera;
	Rigidbody* m_rb = nullptr;
	LaserEmitter m_laser;

	Vec2 m_aimDir{ 0.f, -1.f };
	Vec2 m_beamEnd{};
	float m_fireCooldown = 0.f;
	float m_contactDrillCooldown = 0.f;
	float m_beamFlashTimer = 0.f;
	float m_drillSpin = 0.f;
	bool m_beamIsLaser = false;
	std::mt19937 m_rng;

	HBRUSH m_bodyBrush = nullptr;
	HPEN m_beamPen = nullptr;
	HPEN m_laserPen = nullptr;
	HPEN m_rangePen = nullptr;
	HPEN m_drillPen = nullptr;
};
