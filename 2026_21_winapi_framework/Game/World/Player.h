#pragma once
#include <array>
#include <random>
<<<<<<< Updated upstream
#include <vector>
=======
#include <string>
>>>>>>> Stashed changes
#include "Object.h"
#include "Game/Common/Signal.h"
#include "Game/Mining/Effects/LaserEmitter.h"

class IMineralQuery;
class LaserEmitter;
class ComboOverdrive;
class ICamera;
class IFeatureFlags;
class IHitQueue;
class IStatReader;
class Rigidbody;
struct KillEvent;

class Player final : public Object
{
public:
	Player(
		const IStatReader& stats,
		const IFeatureFlags& features,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		//const ComboOverdrive& overdrive,
		Signal<const KillEvent&>& onKill);
	~Player() override;

	void SetDepthGate(float maxDistance, const wchar_t* unlockHint);
	const wchar_t* GetGateMessage() const;
	bool WasGateBlocked() const { return m_gateFlash > 0.f; }

	void Update() override;
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

	Vec2 GetAimDir() const { return m_aimDir; }
	bool IsDashing() const { return m_dashTimer > 0.f; }
	float GetDashReadyRatio() const;

private:
	void TryFire();
	void StartDash();
	void TickDash(float dt);
	void TickContactDrill(float dt);
<<<<<<< Updated upstream

private:
	static constexpr float DASH_DURATION = 0.20f;
	static constexpr float DASH_COOLDOWN = 2.2f;
	static constexpr float DASH_SPEED = 460.f;
=======
	void ClampToDepthGate();
>>>>>>> Stashed changes

	const IStatReader& m_stats;
	const IFeatureFlags& m_features;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	//const ComboOverdrive& m_overdrive;
	Rigidbody* m_rb = nullptr;
	LaserEmitter m_laser;
	ScopedConnection m_killConn;

	Vec2 m_aimDir{ 0.f, -1.f };
	Vec2 m_dashDir{ 0.f, -1.f };
	Vec2 m_beamEnd{};
	float m_fireCooldown = 0.f;
	float m_contactDrillCooldown = 0.f;
	float m_beamFlashTimer = 0.f;
	float m_dashTimer = 0.f;
	float m_dashCooldown = 0.f;
	float m_dashHitCooldown = 0.f;
	float m_drillSpin = 0.f;
	bool m_beamIsLaser = false;
	std::mt19937 m_rng;
	std::vector<MineralSample> m_dashScratch;

	struct Afterimage { Vec2 pos{}; float life = 0.f; };
	std::array<Afterimage, 12> m_afterimages{};
	size_t m_afterCursor = 0;

	float m_maxDepth = 99999.f;
	std::wstring m_gateHint;
	float m_gateFlash = 0.f;

	HBRUSH m_bodyBrush = nullptr;
	HBRUSH m_overdriveBrush = nullptr;
	HBRUSH m_dashBrush = nullptr;
	HPEN m_beamPen = nullptr;
	HPEN m_overdriveBeamPen = nullptr;
	HPEN m_laserPen = nullptr;
	HPEN m_rangePen = nullptr;
	HPEN m_drillPen = nullptr;
};
