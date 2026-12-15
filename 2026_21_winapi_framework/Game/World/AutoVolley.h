#pragma once
#include <array>
#include <functional>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class AutoVolley final : public Object
{
public:
	AutoVolley(const IStatReader& stats, const IFeatureFlags& features, IHitQueue& queue,
		const IMineralQuery& query, const ICamera& camera, std::function<Vec2()> anchor);
	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	struct Drill
	{
		Vec2 pos{}, dir{};
		MineralHandle previous{};
		int hits = 0;
		float life = 0.f;
	};
	void Launch(Vec2 origin);
	void Discharge(Vec2 origin);
	const IStatReader& m_stats;
	const IFeatureFlags& m_features;
	IHitQueue& m_queue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_anchor;
	std::array<Drill, 12> m_drills{};
	std::vector<Vec2> m_arc;
	std::vector<MineralSample> m_candidates;
	float m_reload = 0.15f;
	float m_charge = 0.55f;
	float m_flash = 0.f;
};
