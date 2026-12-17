#pragma once
#include <array>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "Object.h"
#include "Game/World/FollowCamera.h"
#include "Game/Domain/StatSheet.h"
#include "Game/Mining/HitTypes.h"
#include "Game/World/MineralPool.h"
#include "Game/World/SpatialGrid.h"

class MineralField final : public Object
{
public:
	static constexpr float CHUNK_SIZE = 220.f;

	MineralField(const StatSheet& stats, const FollowCamera& camera, uint32_t collected);
	~MineralField() override;

	void Update() override;
	void Render(HDC hdc) override;

	void QueryCircle(
		Vec2 center,
		float radius,
		std::vector<MineralSample>& out,
		MineralHandle exclude = {}) const;

	void QueryRay(
		Vec2 origin,
		Vec2 dir,
		float maxDistance,
		float thickness,
		std::vector<MineralSample>& out) const;

	std::optional<MineralSample> Nearest(
		Vec2 pos,
		float maxRadius,
		MineralHandle exclude = {}) const;

	std::optional<MineralSample> Get(MineralHandle handle) const;
	MineralHandle GetFocusedCore() const { return m_focusedCore; }
	PushOutResult ResolveBodyContact(Vec2 pos, float bodyRadius) const;

	HitResult ApplyHit(const HitRequest& request);


private:
	MineralHandle m_focusedCore{};
	static int64_t PackChunk(int32_t cx, int32_t cy);
	static uint64_t HashU64(uint64_t a, uint64_t b);

	void UpdateChunksAround(Vec2 centerPos);
	void LoadChunk(int32_t cx, int32_t cy);
	void UnloadChunk(int64_t chunkKey);
	void SpawnCores(uint32_t collected);
	MineralType RollTypeForDistance(float dist, uint32_t& rngState) const;
	bool TryAddMineral(
		Vec2 pos,
		MineralType type,
		float hpOverride,
		int64_t chunkKey,
		uint64_t persistentId,
		bool isPersistentCore,
		std::vector<MineralHandle>* chunkBucket);
	bool IsOverlappingExisting(Vec2 pos, float radius) const;
	static MineralSample ToSample(MineralHandle handle, const MineralEntity& e);

private:
	uint64_t m_runSeed = 1;
	const StatSheet& m_stats;
	const FollowCamera& m_camera;

	MineralPool m_pool;
	SpatialGrid<MineralHandle> m_grid;
	std::vector<MineralHandle> m_coreHandles;
	float m_animTime = 0.f;
	float m_maxMineralRadius = 28.f;

	int32_t m_lastCenterCx = INT32_MAX;
	int32_t m_lastCenterCy = INT32_MAX;

	std::unordered_map<int64_t, std::vector<MineralHandle>> m_loadedChunks;
	std::unordered_set<uint64_t> m_brokenIds;

	// Cached GDI resources
	std::array<HBRUSH, ToIndex(MineralType::Count)> m_brushes{};
	HBRUSH m_flashBrush = nullptr;
	HBRUSH m_hpBgBrush = nullptr;
	HBRUSH m_hpFgBrush = nullptr;
	HPEN m_outlinePen = nullptr;
	HPEN m_coreRingPen = nullptr;
	HPEN m_resonancePen = nullptr;
};
