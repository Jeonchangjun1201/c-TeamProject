#pragma once

#include "Object.h"
#include "Game/World/FuelTank.h"

class Hud final : public Object
{
public:
	explicit Hud(const FuelTank& fuel);
	~Hud() override;

	void Render(HDC hdc) override;

private:
	const FuelTank& m_fuel;
	HBRUSH m_gaugeBgBrush = nullptr;
	HBRUSH m_gaugeFgBrush = nullptr;
	HBRUSH m_gaugeLowBrush = nullptr;
};
