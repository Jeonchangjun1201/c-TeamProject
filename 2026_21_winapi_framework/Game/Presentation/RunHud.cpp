#include "pch.h"
#include "Game/Presentation/RunHud.h"
#include "Game/Data/DepthTable.h"

RunHud::RunHud(
	const RunLedger& ledger,
	const ICamera& camera,
	const IMineralQuery& query,
	std::function<Vec2()> getPlayerPos,
	const wchar_t* buildSummary)
	: m_ledger(ledger)
	, m_camera(camera)
	, m_query(query)
	, m_getPlayerPos(std::move(getPlayerPos))
	, m_buildSummary(buildSummary ? buildSummary : L"")
{
	SetZOrder(20);
	m_barBrush = ::CreateSolidBrush(RGB(14, 18, 28));
	m_compassPen = ::CreatePen(PS_SOLID, 2, RGB(255, 120, 85));
}

RunHud::~RunHud()
{
	if (m_barBrush) ::DeleteObject(m_barBrush);
	if (m_compassPen) ::DeleteObject(m_compassPen);
}

void RunHud::Update()
{
	const Vec2 playerPos = m_getPlayerPos ? m_getPlayerPos() : Vec2{};
	const wchar_t* zone = GetDepthZoneName(playerPos.Length());
	if (m_lastZone.empty())
	{
		m_lastZone = zone;
	}
	else if (m_lastZone != zone)
	{
		m_lastZone = zone;
		m_bannerText = zone;
		m_bannerTimer = 1.5f;
	}

	if (m_bannerTimer > 0.f)
		m_bannerTimer = std::max(0.f, m_bannerTimer - fDT);
}

void RunHud::RenderCoreCompass(HDC hdc, Vec2 playerPos) const
{
	auto coreOpt = m_query.GetCoreWorldPos();
	if (!coreOpt) return;

	const Vec2 corePos = *coreOpt;
	const Vec2 toCore = corePos - playerPos;
	const float dist = toCore.Length();
	if (dist < 1.f) return;

	const Vec2 dir = toCore / dist;
	const Vec2 playerSc = m_camera.WorldToScreen(playerPos);

	if (m_camera.IsVisible(corePos, -24.f))
	{
		const Vec2 coreSc = m_camera.WorldToScreen(corePos);
		Utils::DrawTextColorBox(hdc, { coreSc.x, coreSc.y - 42.f }, { 90.f, 14.f },
			L"심층 코어", RGB(255, 140, 100));
		return;
	}

	const Vec2 anchor = playerSc + dir * 52.f;
	const Vec2 tip = anchor + dir * 10.f;
	const Vec2 perp{ -dir.y, dir.x };
	const Vec2 left = anchor - dir * 2.f + perp * 5.f;
	const Vec2 right = anchor - dir * 2.f - perp * 5.f;

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_compassPen);
	Utils::DrawLine(hdc, left, tip);
	Utils::DrawLine(hdc, right, tip);
	Utils::DrawLine(hdc, left, right);
	::SelectObject(hdc, oldPen);

	Utils::DrawTextColorBox(hdc, anchor + dir * 20.f, { 90.f, 14.f },
		std::format(L"코어 {:.0f}m", dist), RGB(255, 150, 110));
}

void RunHud::RenderZoneBanner(HDC hdc) const
{
	if (m_bannerTimer <= 0.f || m_bannerText.empty())
		return;

	float alpha = 1.f;
	if (m_bannerTimer > 1.1f)
		alpha = (1.5f - m_bannerTimer) / 0.4f;
	else if (m_bannerTimer < 0.4f)
		alpha = m_bannerTimer / 0.4f;
	alpha = std::clamp(alpha, 0.f, 1.f);

	const int shade = static_cast<int>(120 + 100 * alpha);
	Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 58.f }, { 220.f, 22.f },
		m_bannerText, RGB(shade, shade - 20, 80), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void RunHud::Render(HDC hdc)
{
	const Vec2 playerPos = m_getPlayerPos ? m_getPlayerPos() : Vec2{};
	RenderCoreCompass(hdc, playerPos);
	RenderZoneBanner(hdc);

	RECT topBar{ 0, 0, WINDOW_WIDTH, 36 };
	::FillRect(hdc, &topBar, m_barBrush);

	const float depth = playerPos.Length();
	Utils::DrawTextColor(hdc, { 8.f, 10.f },
		std::format(L"{}  {:.0f}m   (바깥일수록 깊고 희귀)",
			GetDepthZoneName(depth), depth),
		RGB(255, 220, 120));

	Utils::DrawTextColorBox(hdc, { 520.f, 18.f }, { 230.f, 20.f },
		std::format(L"머니 +{}", m_ledger.GetMoneyEarned()),
		RGB(120, 230, 160), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	if (!m_gateMessage.empty())
	{
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, WINDOW_HEIGHT * 0.5f - 20.f },
			{ 380.f, 20.f }, m_gateMessage, RGB(255, 120, 120),
			DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	RECT botBar{ 0, WINDOW_HEIGHT - 28, WINDOW_WIDTH, WINDOW_HEIGHT };
	::FillRect(hdc, &botBar, m_barBrush);

	if (!m_buildSummary.empty())
	{
		Utils::DrawTextColor(hdc, { 8.f, WINDOW_HEIGHT - 20.f },
			m_buildSummary, RGB(180, 200, 220));
	}

	Utils::DrawTextColorBox(hdc, { 420.f, WINDOW_HEIGHT - 14.f }, { 360.f, 16.f },
		L"[WASD] 이동  [클릭] 채굴  [ESC] 귀환",
		RGB(150, 165, 185), DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}
