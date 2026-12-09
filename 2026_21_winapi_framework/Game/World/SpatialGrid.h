#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <utility>
#include <vector>
#include "Vec2.h"

// Unbounded uniform spatial grid for infinite world streaming
template<typename HandleT>
class SpatialGrid
{
public:
	explicit SpatialGrid(float cellSize = 40.f)
		: m_cellSize(std::max(8.f, cellSize))
	{
	}

	void Clear()
	{
		m_cells.clear();
	}

	void Insert(HandleT handle, Vec2 pos)
	{
		m_cells[CellCoords(pos)].push_back(handle);
	}

	void Remove(HandleT handle, Vec2 pos)
	{
		auto it = m_cells.find(CellCoords(pos));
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

	std::vector<HandleT> QueryRect(float minX, float minY, float maxX, float maxY) const
	{
		std::vector<HandleT> candidates;
		const int32_t c0 = (std::floor(minX / m_cellSize));
		const int32_t c1 = (std::floor(maxX / m_cellSize));
		const int32_t r0 = (std::floor(minY / m_cellSize));
		const int32_t r1 = (std::floor(maxY / m_cellSize));

		for (int32_t r = r0; r <= r1; ++r)
		{
			for (int32_t c = c0; c <= c1; ++c)
			{
				auto it = m_cells.find({c, r});
				if (it == m_cells.end())
					continue;
				for (const HandleT& handle : it->second)
					candidates.push_back(handle);
			}
		}
		return candidates;
	}

private:
	using CellKey = std::pair<int32_t, int32_t>;

	CellKey CellCoords(Vec2 pos) const
	{
		const int32_t cx = static_cast<int32_t>(std::floor(pos.x / m_cellSize));
		const int32_t cy = static_cast<int32_t>(std::floor(pos.y / m_cellSize));
		return {cx, cy};
	}

private:
	float m_cellSize = 40.f;
	std::map<CellKey, std::vector<HandleT>> m_cells;
};
