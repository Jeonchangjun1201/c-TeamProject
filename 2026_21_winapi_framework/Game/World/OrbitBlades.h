#pragma once
#include <functional>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class OrbitBlades final : public Object
{
public:
	OrbitBlades(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~OrbitBlades() override;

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
	HPEN m_bladePen = nullptr;
	HPEN m_orbitPen = nullptr;
	HBRUSH m_bladeBrush = nullptr;
};
