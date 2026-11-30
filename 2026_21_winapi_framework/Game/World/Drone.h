#pragma once
#include <functional>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"
#include "Game/World/DroneBrain.h"

class Drone final : public Object
{
public:
	Drone(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~Drone() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	DroneBrain m_brain;

	HBRUSH m_bodyBrush = nullptr;
	HPEN m_beamPen = nullptr;
};
