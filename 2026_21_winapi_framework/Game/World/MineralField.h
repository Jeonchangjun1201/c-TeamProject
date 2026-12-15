#pragma once
#include <array>
#include <cstdint>
<<<<<<< Updated upstream
#include <unordered_map>
=======
#include <functional>
>>>>>>> Stashed changes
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
	static constexpr float CHUNK_SIZE = 220.f;

	MineralField(const IStatReader& stats, const ICamera& camera);
	~MineralField() override;

<<<<<<< Updated upstream
=======
	void SetOnMineralSeen(std::function<void(MineralType, float)> cb) { m_onMineralSeen = std::move(cb); }

>>>>>>> Stashed changes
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

	float GetCoreHpRemaining() const;
	bool HasAliveCore() const { return m_coreHandle.IsValid() && m_pool.IsAlive(m_coreHandle); }
	uint32_t GetAliveCount() const { return m_pool.AliveCount(); }

private:
<<<<<<< Updated upstream
	static int64_t PackChunk(int32_t cx, int32_t cy);
	static uint64_t HashU64(uint64_t a, uint64_t b);
=======
	MineralHandle AddMineral(Vec2 pos, MineralType type);
	void PlaceCore();
	void PlaceFragmentCores();
	void EnsureChunk(int32_t cx, int32_t cy);
	void StreamChunksAround(Vec2 worldPos);
	bool OverlapsExisting(Vec2 pos, float radius) const;
	static MineralSample ToSample(MineralHandle handle, const MineralEntity& e);
	static uint64_t PackChunk(int32_t cx, int32_t cy);
>>>>>>> Stashed changes

	void UpdateChunksAround(Vec2 centerPos);
	void LoadChunk(int32_t cx, int32_t cy);
	void UnloadChunk(int64_t chunkKey);
	void SpawnCoreCluster(Vec2 corePos, float coreHp);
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
	const IStatReader& m_stats;
	const ICamera& m_camera;
<<<<<<< Updated upstream

=======
	std::function<void(MineralType, float)> m_onMineralSeen;
>>>>>>> Stashed changes
	MineralPool m_pool;
	SpatialGrid<MineralHandle> m_grid;
	MineralHandle m_coreHandle{};
	Vec2 m_corePos{};
	float m_animTime = 0.f;
	float m_maxMineralRadius = 28.f;

	int32_t m_lastCenterCx = INT32_MAX;
	int32_t m_lastCenterCy = INT32_MAX;

	std::unordered_map<int64_t, std::vector<MineralHandle>> m_loadedChunks;
	std::unordered_set<uint64_t> m_brokenIds;

	// Cached GDI resources
	std::array<HBRUSH, ToIndex(MineralType::Count)> m_brushes{};
	HBRUSH m_flashBrush = nullptr;
<<<<<<< Updated upstream
	HBRUSH m_hpBgBrush = nullptr;
	HBRUSH m_hpFgBrush = nullptr;
	HPEN m_outlinePen = nullptr;
	HPEN m_coreRingPen = nullptr;
	HPEN m_resonancePen = nullptr;
=======
	HPEN m_outlinePen = nullptr;

	static constexpr float kChunkSize = 180.f;
	static constexpr int kGenRadius = 14;      // 초기 원점 반경 (코어 2100 포함)
	static constexpr int kStreamRadius = 3;    // 플레이어 주변 스트리밍
>>>>>>> Stashed changes
};
