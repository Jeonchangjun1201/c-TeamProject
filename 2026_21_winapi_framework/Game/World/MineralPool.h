#pragma once
#include <cstdint>
#include <map>
#include "Vec2.h"
#include "Game/Common/GameTypes.h"

struct MineralEntity
{
	Vec2 pos{};
	float radius = 8.f;
	float hp = 1.f;
	float maxHp = 1.f;
	float flashTimer = 0.f;
	MineralType type = MineralType::Stone;
};

class MineralPool
{
public:
	static constexpr uint32_t CAPACITY = 1536;

	MineralHandle Alloc(MineralEntity*& outEntity)
	{
		outEntity = nullptr;
		if (m_minerals.size() >= CAPACITY || m_nextId == 0)
			return {};

		const MineralHandle handle{ m_nextId++ };
		auto entry = m_minerals.try_emplace(handle.id).first;
		outEntity = &entry->second;
		return handle;
	}

	bool Free(MineralHandle handle)
	{
		return m_minerals.erase(handle.id) != 0;
	}

	MineralEntity* Get(MineralHandle handle)
	{
		auto entry = m_minerals.find(handle.id);
		return entry == m_minerals.end() ? nullptr : &entry->second;
	}

	const MineralEntity* Get(MineralHandle handle) const
	{
		auto entry = m_minerals.find(handle.id);
		return entry == m_minerals.end() ? nullptr : &entry->second;
	}

	template<typename Fn>
	void ForEachAlive(Fn&& fn)
	{
		for (auto& [id, mineral] : m_minerals)
			fn(MineralHandle{ id }, mineral);
	}

	template<typename Fn>
	void ForEachAlive(Fn&& fn) const
	{
		for (const auto& [id, mineral] : m_minerals)
			fn(MineralHandle{ id }, mineral);
	}

	uint32_t AliveCount() const { return static_cast<uint32_t>(m_minerals.size()); }

private:
	std::map<uint64_t, MineralEntity> m_minerals;
	uint64_t m_nextId = 1;
};
