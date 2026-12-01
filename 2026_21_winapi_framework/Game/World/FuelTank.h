#pragma once
#include "Game/Common/Signal.h"

class FuelTank
{
public:
	explicit FuelTank(float maxFuel);

	void Tick(float dt, float drainPerSecond);
	void Refill(float seconds);
	float GetRemaining() const { return m_remaining; }
	float GetMax() const { return m_maxFuel; }
	float GetRatio() const { return (m_maxFuel > 0.f) ? (m_remaining / m_maxFuel) : 0.f; }
	bool IsEmpty() const { return m_empty; }
	void ForceEmpty();

	Signal<>& OnEmpty() { return m_onEmpty; }

private:
	float m_maxFuel = 20.f;
	float m_remaining = 20.f;
	bool m_empty = false;
	Signal<> m_onEmpty;
};
