#pragma once
#include <functional>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class OreRocket final : public Object
{
public:
	OreRocket(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~OreRocket() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	struct Rocket
	{
		Vec2 pos{};
		Vec2 vel{};
		MineralHandle target{};
		float life = 0.f;
		bool alive = false;
	};

	void Launch();
	void Detonate(const Vec2& pos);

	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	float m_fireCd = 0.f;
	float m_blastFlash = 0.f;
	Vec2 m_blastPos{};
	float m_blastRadius = 0.f;
	std::vector<Rocket> m_rockets;
	std::vector<MineralSample> m_scratch;
	HPEN m_pen = nullptr;
	HBRUSH m_brush = nullptr;
	HPEN m_blastPen = nullptr;
};
