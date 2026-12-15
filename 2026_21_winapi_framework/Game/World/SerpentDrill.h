#pragma once
#include <array>
#include <functional>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class SerpentDrill final : public Object
{
public:
	static constexpr int MAX_SEGMENTS = 16;

	SerpentDrill(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~SerpentDrill() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	std::array<Vec2, MAX_SEGMENTS> m_segments{};
	int m_active = 0;
	bool m_initialized = false;
	float m_hitCooldown = 0.f;
	HPEN m_bodyPen = nullptr;
	HBRUSH m_headBrush = nullptr;
	HBRUSH m_segBrush = nullptr;
};
