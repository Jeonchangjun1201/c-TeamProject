#pragma once
#include <functional>
#include <string>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Mining/IMineralQuery.h"
#include "Game/Scenes/RunLedger.h"

class RunHud final : public Object
{
public:
	RunHud(
		const RunLedger& ledger,
		const ICamera& camera,
		const IMineralQuery& query,
		std::function<Vec2()> getPlayerPos,
		const wchar_t* buildSummary = L"");
	~RunHud() override;

	void SetBuildSummary(const wchar_t* text) { m_buildSummary = text ? text : L""; }
	void SetGateMessage(const wchar_t* text) { m_gateMessage = text ? text : L""; }
	void Update() override;
	void Render(HDC hdc) override;

private:
	void RenderCoreCompass(HDC hdc, Vec2 playerPos) const;
	void RenderZoneBanner(HDC hdc) const;

	const RunLedger& m_ledger;
	const ICamera& m_camera;
	const IMineralQuery& m_query;
	std::function<Vec2()> m_getPlayerPos;
	std::wstring m_buildSummary;
	std::wstring m_gateMessage;
	std::wstring m_lastZone;
	std::wstring m_bannerText;
	float m_bannerTimer = 0.f;

	HBRUSH m_barBrush = nullptr;
	HPEN m_compassPen = nullptr;
};
