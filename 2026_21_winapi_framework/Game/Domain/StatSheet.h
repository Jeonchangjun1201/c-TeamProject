#pragma once
#include <array>
#include "Game/Common/GameTypes.h"

class StatSheet
{
public:
	StatSheet();

	void SetBase(StatId id, float value);
	void AddFlat(StatId id, float delta);
	void AddPercent(StatId id, float delta);
	void Multiply(StatId id, float factor);
	void Bake();

	float Get(StatId id) const;

private:
	struct Entry
	{
		float base = 0.f;
		float flat = 0.f;
		float addPct = 0.f;
		float mult = 1.f;
		float cached = 0.f;
	};

	std::array<Entry, ToIndex(StatId::Count)> m_entries{};
};
