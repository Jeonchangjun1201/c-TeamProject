#pragma once
#include <functional>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class FlameField final : public Object
{
public:
	FlameField(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~FlameField() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	float m_pulseCooldown = 0.f;
	float m_pulseLife = 0.f;
	float m_tickTimer = 0.f;
	int m_ticksLeft = 0;
	float m_activeRadius = 0.f;
	std::vector<MineralSample> m_scratch;
	HPEN m_pen = nullptr;
};
