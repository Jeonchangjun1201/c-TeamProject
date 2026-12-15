#pragma once
#include <functional>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class BoomerangWeapon final : public Object
{
public:
	BoomerangWeapon(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos,
		std::function<Vec2()> getAimDir);
	~BoomerangWeapon() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	struct Boom
	{
		Vec2 pos{};
		Vec2 dir{};
		float travel = 0.f;
		float maxDist = 110.f;
		bool returning = false;
		float hitCd = 0.f;
		bool alive = false;
	};

	void Launch();
	void HitNear(Boom& b, float dmg);

	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	std::function<Vec2()> m_getAimDir;
	float m_fireCd = 0.f;
	std::vector<Boom> m_booms;
	std::vector<MineralSample> m_scratch;
	HPEN m_pen = nullptr;
	HBRUSH m_brush = nullptr;
};
