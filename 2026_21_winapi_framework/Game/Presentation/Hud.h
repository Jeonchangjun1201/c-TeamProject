#pragma once
#include <functional>
#include "Object.h"
#include "Game/Scenes/RunLedger.h"
#include "Game/World/FuelTank.h"

class Hud final : public Object
{
public:
	Hud(
		const FuelTank& fuel,
		const RunLedger& ledger,
		std::function<Vec2()> getPlayerPos);
	~Hud() override = default;

	void Render(HDC hdc) override;

private:
	const FuelTank& m_fuel;
	const RunLedger& m_ledger;
	std::function<Vec2()> m_getPlayerPos;
};
