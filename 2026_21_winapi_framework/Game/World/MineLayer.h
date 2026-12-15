#pragma once
#include <functional>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IHitQueue.h"
#include "Game/Mining/IMineralQuery.h"

class MineLayer final : public Object
{
public:
	MineLayer(
		const IStatReader& stats,
		IHitQueue& hitQueue,
		const IMineralQuery& query,
		const ICamera& camera,
		std::function<Vec2()> getAnchorPos);
	~MineLayer() override;

	void FixedUpdate(float dt) override;
	void Render(HDC hdc) override;

private:
	struct Mine
	{
		Vec2 pos{};
		float fuse = 0.f;
		bool alive = false;
	};

	void DropMine();
	void Explode(Mine& m);

	const IStatReader& m_stats;
	IHitQueue& m_hitQueue;
	const IMineralQuery& m_query;
	const ICamera& m_camera;
	std::function<Vec2()> m_getAnchorPos;
	float m_dropCd = 0.f;
	Vec2 m_lastDrop{};
	std::vector<Mine> m_mines;
	std::vector<MineralSample> m_scratch;
	HPEN m_pen = nullptr;
	HBRUSH m_brush = nullptr;
	HPEN m_blastPen = nullptr;
	float m_blastFlash = 0.f;
	Vec2 m_blastPos{};
	float m_blastRadius = 0.f;
};
