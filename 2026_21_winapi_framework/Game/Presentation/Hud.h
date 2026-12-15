#pragma once
#include <functional>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Mining/IMineralQuery.h"
#include "Game/Scenes/RunLedger.h"
#include "Game/World/ComboOverdrive.h"
#include "Game/World/FuelTank.h"

class Hud final : public Object
{
public:
	Hud(
		const FuelTank& fuel,
		const RunLedger& ledger,
		const ComboOverdrive& overdrive,
		const ICamera& camera,
		const IMineralQuery& query,
		const IFeatureFlags& features,
		std::function<Vec2()> getPlayerPos,
		std::function<float()> getDashRatio);
	~Hud() override;

	void Render(HDC hdc) override;

private:
	void RenderCoreCompass(HDC hdc, Vec2 playerPos) const;
	void RenderBuildSummary(HDC hdc) const;

private:
	const FuelTank& m_fuel;
	const RunLedger& m_ledger;
	const ComboOverdrive& m_overdrive;
	const ICamera& m_camera;
	const IMineralQuery& m_query;
	const IFeatureFlags& m_features;
	std::function<Vec2()> m_getPlayerPos;
	std::function<float()> m_getDashRatio;

	HBRUSH m_barBrush = nullptr;
	HBRUSH m_gaugeBgBrush = nullptr;
	HBRUSH m_gaugeFgBrush = nullptr;
	HBRUSH m_gaugeLowBrush = nullptr;
	HBRUSH m_overdriveBrush = nullptr;
	HBRUSH m_dashReadyBrush = nullptr;
	HBRUSH m_dashChargeBrush = nullptr;
	HPEN m_compassPen = nullptr;
};
