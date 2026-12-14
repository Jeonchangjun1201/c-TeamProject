#pragma once
#include <array>
#include <cstdint>
#include <unordered_set>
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

	HitResult ApplyHit(const HitRequest& request) override;

	uint32_t GetAliveCount() const { return m_pool.AliveCount(); }
	bool IsCoreAlive() const { return m_coreAlive; }

private:
	MineralHandle AddMineral(Vec2 pos, MineralType type);
	void PlaceCore();
	void StreamAround(Vec2 center);
	void EnsureChunk(int32_t cx, int32_t cy);
	static MineralSample ToSample(MineralHandle handle, const MineralEntity& e);
	static uint64_t PackChunk(int32_t cx, int32_t cy);

private:
	const IStatReader& m_stats;
	const ICamera& m_camera;

	MineralPool m_pool;
	SpatialGrid<MineralHandle> m_grid;
	float m_maxMineralRadius = 28.f;

	std::unordered_set<uint64_t> m_generatedChunks; // 이미 광물을 심은 청크
	Vec2 m_corePos{};
	MineralHandle m_coreHandle{};
	bool m_coreAlive = false;

	std::array<HBRUSH, ToIndex(MineralType::Count)> m_brushes{};
	HBRUSH m_flashBrush = nullptr;
	HBRUSH m_hpBgBrush = nullptr;
	HBRUSH m_hpFgBrush = nullptr;
	HPEN m_outlinePen = nullptr;

	static constexpr float kChunkSize = 180.f; // 한 칸 크기 (월드 단위)
	static constexpr int kStreamRadius = 3;    // 카메라 주변 몇 청크까지 생성할지
};
