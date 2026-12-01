#pragma once
#include <array>
#include <cstdint>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IDamageReceiver.h"
#include "Game/Mining/IMineralQuery.h"
#include "Game/World/MineralPool.h"
#include "Game/World/SpatialGrid.h"

class MineralField final : public Object, public IMineralQuery, public IDamageReceiver
{
public:
	MineralField(const IStatReader& stats, const ICamera& camera);
	~MineralField() override;

	void Update() override;
	void Render(HDC hdc) override;

	// IMineralQuery
	void QueryCircle(
		Vec2 center,
		float radius,
		std::vector<MineralSample>& out,
		MineralHandle exclude = {}) const override;

	void QueryRay(
		Vec2 origin,
		Vec2 dir,
		float maxDistance,
		float thickness,
		std::vector<MineralSample>& out) const override;

	std::optional<MineralSample> Nearest(
		Vec2 pos,
		float maxRadius,
		MineralHandle exclude = {}) const override;

	std::optional<MineralSample> Get(MineralHandle handle) const override;
	PushOutResult ResolveBodyContact(Vec2 pos, float bodyRadius) const override;
	std::optional<Vec2> GetCoreWorldPos() const override;

	// IDamageReceiver
	HitResult ApplyHit(const HitRequest& request) override;

	uint32_t GetAliveCount() const { return m_pool.AliveCount(); }

private:
	void AddMineral(Vec2 pos, MineralType type);
	static MineralSample ToSample(MineralHandle handle, const MineralEntity& e);

private:
	const IStatReader& m_stats;
	const ICamera& m_camera;

	MineralPool m_pool;
	SpatialGrid<MineralHandle> m_grid;
	float m_maxMineralRadius = 28.f;

	// Cached GDI resources
	std::array<HBRUSH, ToIndex(MineralType::Count)> m_brushes{};
	HBRUSH m_flashBrush = nullptr;
	HBRUSH m_hpBgBrush = nullptr;
	HBRUSH m_hpFgBrush = nullptr;
	HPEN m_outlinePen = nullptr;
};
