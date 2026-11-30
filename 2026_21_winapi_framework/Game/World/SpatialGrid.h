#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include "Vec2.h"

// Unbounded uniform spatial hash grid for infinite world streaming
template<typename HandleT>
class SpatialGrid
{
public:
	explicit SpatialGrid(float cellSize = 40.f)
		: m_cellSize(std::max(8.f, cellSize))
	{
		m_cells.reserve(512);
	}

	void Clear()
	{
		m_cells.clear();
	}

	void Insert(HandleT handle, Vec2 pos)
	{
		m_cells[PackCell(pos)].push_back(handle);
	}

	void Remove(HandleT handle, Vec2 pos)
	{
		auto it = m_cells.find(PackCell(pos));
		if (it == m_cells.end())
			return;
		auto& cell = it->second;
		for (size_t i = 0; i < cell.size(); ++i)
		{
			if (cell[i] == handle)
			{
				cell[i] = cell.back();
				cell.pop_back();
				if (cell.empty())
					m_cells.erase(it);
				return;
			}
		}
	}

	template<typename Visitor>
	void QueryRect(float minX, float minY, float maxX, float maxY, Visitor&& visitor) const
	{
		const int32_t c0 = static_cast<int32_t>(std::floor(minX / m_cellSize));
		const int32_t c1 = static_cast<int32_t>(std::floor(maxX / m_cellSize));
		const int32_t r0 = static_cast<int32_t>(std::floor(minY / m_cellSize));
		const int32_t r1 = static_cast<int32_t>(std::floor(maxY / m_cellSize));

		for (int32_t r = r0; r <= r1; ++r)
		{
			for (int32_t c = c0; c <= c1; ++c)
			{
				auto it = m_cells.find(PackCoords(c, r));
				if (it == m_cells.end())
					continue;
				for (const auto& handle : it->second)
				{
					visitor(handle);
				}
			}
		}
	}

private:
	static int64_t PackCoords(int32_t cx, int32_t cy)
	{
		return (static_cast<int64_t>(cx) << 32) | static_cast<uint32_t>(cy);
	}

	int64_t PackCell(Vec2 pos) const
	{
		const int32_t cx = static_cast<int32_t>(std::floor(pos.x / m_cellSize));
		const int32_t cy = static_cast<int32_t>(std::floor(pos.y / m_cellSize));
		return PackCoords(cx, cy);
	}

private:
	float m_cellSize = 40.f;
	std::unordered_map<int64_t, std::vector<HandleT>> m_cells;
};
