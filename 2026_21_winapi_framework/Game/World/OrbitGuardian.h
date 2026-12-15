#pragma once
#include <functional>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class OrbitGuardian final : public Object
{
public:
	OrbitGuardian(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~OrbitGuardian() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	float m_angle = 0.f;
	float m_hitCooldown = 0.f;
	std::vector<MineralSample> m_scratch;
	std::vector<Vec2> m_bladePos;
	HPEN m_pen = nullptr;
	HBRUSH m_brush = nullptr;
};
