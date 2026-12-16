#pragma once

class FuelTank
{
public:
	explicit FuelTank(float maxFuel);

	void Tick(float dt, float drainPerSecond);
	void Refill(float seconds);
	float GetRatio() const { return (m_maxFuel > 0.f) ? (m_remaining / m_maxFuel) : 0.f; }
	bool IsEmpty() const { return m_remaining <= 0.f; }

private:
	float m_maxFuel = 20.f;
	float m_remaining = 20.f;
};
