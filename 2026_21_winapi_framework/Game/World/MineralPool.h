#pragma once
#include <array>
#include <cstdint>
#include <vector>
#include "Vec2.h"
#include "Game/Common/GameTypes.h"

struct MineralEntity
{
	Vec2 pos{};
	float radius = 8.f;
	float hp = 1.f;
	float maxHp = 1.f;
	float flashTimer = 0.f;
	float depthRewardMult = 1.f;
	int64_t chunkKey = 0;
	uint64_t persistentId = 0;
	MineralType type = MineralType::Stone;
	bool alive = false;
	bool isPersistentCore = false;
	uint32_t coreBit = 0;
};

class MineralPool
{
public:
	static constexpr uint32_t CAPACITY = 1536;

	MineralPool()
	{
		Reset();
	}

	void Reset()
	{
		m_aliveCount = 0;
		m_freeList.clear();
		m_freeList.reserve(CAPACITY);
		for (uint32_t i = 0; i < CAPACITY; ++i)
		{
			m_slots[i].data = MineralEntity{};
			m_slots[i].generation = 1;
			m_freeList.push_back(CAPACITY - 1 - i);
		}
	}

	MineralHandle Alloc(MineralEntity*& outEntity)
	{
		if (m_freeList.empty())
		{
			outEntity = nullptr;
			return MineralHandle{};
		}
		const uint32_t idx = m_freeList.back();
		m_freeList.pop_back();
		Slot& slot = m_slots[idx];
		slot.data = MineralEntity{};
		slot.data.alive = true;
		++m_aliveCount;
		outEntity = &slot.data;
		return MineralHandle{ idx, slot.generation };
	}

	bool Free(MineralHandle handle)
	{
		if (!IsAlive(handle))
			return false;
		Slot& slot = m_slots[handle.index];
		slot.data.alive = false;
		++slot.generation;
		if (slot.generation == 0)
			slot.generation = 1;
		m_freeList.push_back(handle.index);
		--m_aliveCount;
		return true;
	}

	bool IsAlive(MineralHandle handle) const
	{
		if (!handle.IsValid() || handle.index >= CAPACITY)
			return false;
		const Slot& slot = m_slots[handle.index];
		return slot.data.alive && slot.generation == handle.generation;
	}

	MineralEntity* Get(MineralHandle handle)
	{
		if (!IsAlive(handle))
			return nullptr;
		return &m_slots[handle.index].data;
	}

	const MineralEntity* Get(MineralHandle handle) const
	{
		if (!IsAlive(handle))
			return nullptr;
		return &m_slots[handle.index].data;
	}

	template<typename Fn>
	void ForEachAlive(Fn&& fn)
	{
		for (uint32_t i = 0; i < CAPACITY; ++i)
		{
			if (m_slots[i].data.alive)
			{
				fn(MineralHandle{ i, m_slots[i].generation }, m_slots[i].data);
			}
		}
	}

	template<typename Fn>
	void ForEachAlive(Fn&& fn) const
	{
		for (uint32_t i = 0; i < CAPACITY; ++i)
		{
			if (m_slots[i].data.alive)
			{
				fn(MineralHandle{ i, m_slots[i].generation }, m_slots[i].data);
			}
		}
	}

	uint32_t AliveCount() const { return m_aliveCount; }

private:
	struct Slot
	{
		MineralEntity data{};
		uint32_t generation = 1;
	};

	std::array<Slot, CAPACITY> m_slots{};
	std::vector<uint32_t> m_freeList;
	uint32_t m_aliveCount = 0;
};
