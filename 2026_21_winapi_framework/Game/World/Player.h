#pragma once
#include <random>
#include "Object.h"
#include "Game/Mining/Effects/LaserEmitter.h"

class IMineralQuery;
class LaserEmitter;
class ICamera;
class IFeatureFlags;
class IHitQueue;
class IStatReader;
class Rigidbody;

class Player final : public Object
{
public:
	Player(
		const IStatReader& stats,
		const IFeatureFlags& features,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera);
	~Player() override;

	void Update() override;
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

	Vec2 GetAimDir() const { return m_aimDir; }

private:
	void TryFire();
	void TickContactDrill(float dt);

private:

	const IStatReader& m_stats;
	const IFeatureFlags& m_features;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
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
