#pragma once
#include <cstdint>
#include <map>
#include "Vec2.h"
#include "Game/Common/GameTypes.h"

// 광물 하나의 실제 데이터
struct MineralEntity
{
	Vec2 pos{};                 // 월드 좌표
	float radius = 8.f;         // 충돌 및 타격 판정 반지름
	float hp = 1.f;             // 현재 체력
	float maxHp = 1.f;          // 최대 체력
	float flashTimer = 0.f;     // 피격 표시가 남은 시간
	MineralType type = MineralType::Stone;
};

class MineralPool
{
public:
	// 동시에 보관할 수 있는 광물의 최대 개수
	static constexpr uint32_t CAPACITY = 1536;

	// 새 광물의 핸들을 반환하고, 실제 광물의 주소를 outEntity에 넣는다.
	MineralHandle Alloc(MineralEntity*& outEntity)
	{
		outEntity = nullptr;
		// 풀이 가득 찼거나 ID를 소진하면 빈 핸들을 반환한다.
		if (m_minerals.size() >= CAPACITY || m_nextId == 0)
			return {};

		// 현재 ID를 사용하고 다음에 쓸 ID를 하나 올린다.
		const MineralHandle handle{ m_nextId++ };
		// .first는 추가된 항목을 가리키는 반복자다.
		auto entry = m_minerals.try_emplace(handle.id).first;
		// 항목의 first는 ID, second는 실제 광물 데이터다.
		outEntity = &entry->second;
		return handle;
	}

	// 해당 ID의 광물을 제거했으면 true를 반환한다.
	bool Free(MineralHandle handle)
	{
		return m_minerals.erase(handle.id) != 0;
	}

	// ID로 광물을 찾는다. 없으면 nullptr을 반환한다.
	MineralEntity* Get(MineralHandle handle)
	{
		auto entry = m_minerals.find(handle.id);
		return entry == m_minerals.end() ? nullptr : &entry->second;
	}

	// 읽기 전용 풀에서 광물을 조회하는 버전이다.
	const MineralEntity* Get(MineralHandle handle) const
	{
		auto entry = m_minerals.find(handle.id);
		return entry == m_minerals.end() ? nullptr : &entry->second;
	}

	// 현재 풀에 있는 광물마다 fn을 호출한다. 광물은 수정 가능한 참조로 전달한다.
	template<typename Fn>
	void ForEachAlive(Fn&& fn)
	{
		for (auto& [id, mineral] : m_minerals)
			fn(MineralHandle{ id }, mineral);
	}

	// 읽기 전용 순회에서는 각 광물을 const 참조로 전달한다.
	template<typename Fn>
	void ForEachAlive(Fn&& fn) const
	{
		for (const auto& [id, mineral] : m_minerals)
			fn(MineralHandle{ id }, mineral);
	}

	// 현재 풀에 남아 있는 광물의 개수
	uint32_t AliveCount() const { return static_cast<uint32_t>(m_minerals.size()); }

private:
	std::map<uint64_t, MineralEntity> m_minerals; // 광물 ID와 실제 데이터
	uint64_t m_nextId = 1; // 0은 빈 핸들에 쓰므로 1부터 시작한다.
};
