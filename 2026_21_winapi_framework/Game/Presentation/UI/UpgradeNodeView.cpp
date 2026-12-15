#include "pch.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"
#include "Game/Presentation/UI/SkillIconDrawer.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"

namespace
{
<<<<<<< Updated upstream
	// fraction 0 draws nothing, 1 draws a full circle. Partial fill starts at 12 o'clock and runs clockwise.
=======
>>>>>>> Stashed changes
	void DrawLevelRing(HDC hdc, Vec2 center, float radius, float fraction, int width, COLORREF color)
	{
		if (radius <= 0.5f || width <= 0 || fraction <= 0.f)
			return;

		LOGBRUSH brush{ BS_SOLID, color, 0 };
		HPEN pen = ::ExtCreatePen(
			PS_GEOMETRIC | PS_SOLID | PS_ENDCAP_FLAT | PS_JOIN_ROUND,
<<<<<<< Updated upstream
			static_cast<DWORD>(width),
			&brush,
			0,
			nullptr);
=======
			static_cast<DWORD>(width), &brush, 0, nullptr);
>>>>>>> Stashed changes
		HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));

		if (fraction >= 0.999f)
		{
			Utils::DrawEllipse(hdc, center, { radius * 2.f, radius * 2.f });
		}
		else
		{
			const float sweep = fraction * (PI * 2.f);
			const int steps = std::clamp(static_cast<int>(std::ceil(sweep / DegToRad(7.f))), 2, 60);
			POINT points[61]{};
			const float start = -PI * 0.5f;
			for (int i = 0; i <= steps; ++i)
			{
				const float t = start + sweep * (static_cast<float>(i) / static_cast<float>(steps));
				const Vec2 p = center + Vec2::FromAngle(t) * radius;
				points[i] = POINT{
					static_cast<LONG>(std::lround(p.x)),
					static_cast<LONG>(std::lround(p.y))
				};
			}
			::Polyline(hdc, points, steps + 1);
		}

		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
		::DeleteObject(pen);
	}
}

UpgradeNodeView::UpgradeNodeView(
	UpgradeId id,
	const UpgradeTree& tree,
	const IWallet& wallet,
	std::function<bool(UpgradeId)> onBuy)
	: m_id(id)
	, m_tree(tree)
	, m_wallet(wallet)
	, m_onBuy(std::move(onBuy))
{
<<<<<<< Updated upstream
	const UpgradeDef& def = GetUpgradeDef(id);
	m_radius = def.nodeRadius;
	SetPos(SkillTreeLayout::NodePos(def));
	SetSize({ m_radius * 2.f, m_radius * 2.f });
=======
	SetPos(SkillTreeLayout::NodePos(GetUpgradeDef(id)));
	m_baseSize = { SKILL_NODE_RADIUS * 2.f, SKILL_NODE_RADIUS * 2.f };
	SetSize(m_baseSize);
>>>>>>> Stashed changes
	SetZOrder(2);
}

bool UpgradeNodeView::HitTest(Vec2 point) const
{
<<<<<<< Updated upstream
	const float hitR = m_radius + 6.f;
	return (point - GetPos()).LengthSquared() <= hitR * hitR;
}

void UpgradeNodeView::Update()
{
	m_animTime += fDT;
	UIElement::Update();
=======
	if (m_buyFlash > 0.f)
		return RGB(255, 230, 120);
	if (m_tree.CanBuy(m_id, m_wallet))
		return RGB(42, 118, 86);
	if (m_tree.IsUnlocked(m_id))
		return RGB(55, 91, 130);
	return RGB(40, 46, 58);
>>>>>>> Stashed changes
}

void UpgradeNodeView::OnClick()
{
<<<<<<< Updated upstream
	if (m_onBuy)
		m_onBuy(m_id);
=======
	if (m_onBuy && m_onBuy(m_id))
		m_buyFlash = 0.28f;
}

void UpgradeNodeView::Update()
{
	UIElement::Update();
	if (m_buyFlash > 0.f)
		m_buyFlash = std::max(0.f, m_buyFlash - fDT);

	const float hoverScale = IsHovered() ? 1.16f : 1.f;
	const float flashScale = m_buyFlash > 0.f ? 1.22f : 1.f;
	SetSize({ m_baseSize.x * std::max(hoverScale, flashScale),
		m_baseSize.y * std::max(hoverScale, flashScale) });
>>>>>>> Stashed changes
}

void UpgradeNodeView::Render(HDC hdc)
{
	const UpgradeDef& def = GetUpgradeDef(m_id);
	const int lv = m_tree.GetLevel(m_id);
	const bool unlocked = m_tree.IsUnlocked(m_id);
<<<<<<< Updated upstream
	const bool canBuy = m_tree.CanBuy(m_id, m_wallet);
	const bool invested = (lv > 0);
	const bool hub = def.hub;

	const Vec2 p = GetPos();
	const float pulse = 0.5f + 0.5f * std::sin(m_animTime * 4.5f);
	const float r = m_radius + (IsHovered() ? 1.5f : 0.f);
	const float fraction = (def.maxLevel > 0)
		? std::clamp(static_cast<float>(lv) / static_cast<float>(def.maxLevel), 0.f, 1.f)
		: 0.f;
	const float ringR = m_radius + 4.5f;

	if (hub && !unlocked)
	{
		HPEN auraPen = ::CreatePen(PS_SOLID, 1, RGB(120, 46, 42));
		HPEN oldPen = (HPEN)::SelectObject(hdc, auraPen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
		const float auraR = r + 4.f + pulse * 2.f;
		Utils::DrawEllipse(hdc, p, { auraR * 2.f, auraR * 2.f });
		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
		::DeleteObject(auraPen);
	}
	else if (unlocked)
	{
		const COLORREF track = canBuy ? RGB(96, 112, 138) : RGB(46, 56, 74);
		DrawLevelRing(hdc, p, ringR, 1.f, 2, track);
		DrawLevelRing(hdc, p, ringR, fraction, 3, RGB(255, 218, 38));
	}
	else if (IsHovered())
	{
		HPEN auraPen = ::CreatePen(PS_SOLID, 1, RGB(170, 195, 225));
		HPEN oldPen = (HPEN)::SelectObject(hdc, auraPen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
		Utils::DrawEllipse(hdc, p, { (ringR + 3.f) * 2.f, (ringR + 3.f) * 2.f });
		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
		::DeleteObject(auraPen);
	}

	COLORREF fill = RGB(18, 22, 32);
	COLORREF border = RGB(58, 68, 88);
	COLORREF iconColor = RGB(82, 94, 118);

	if (hub && !unlocked)
	{
		fill = RGB(36, 18, 22);
		border = RGB(140, 56, 52);
		iconColor = RGB(185, 78, 68);
	}
	else if (invested)
	{
		fill = hub ? RGB(255, 228, 125) : RGB(242, 246, 252);
		border = RGB(255, 218, 38);
		iconColor = RGB(16, 20, 30);
	}
	else if (canBuy)
	{
		fill = RGB(230, 238, 250);
		border = RGB(255, 255, 255);
		iconColor = RGB(18, 24, 36);
	}
	else if (unlocked)
	{
		fill = RGB(26, 33, 48);
		border = RGB(150, 168, 195);
		iconColor = RGB(205, 218, 236);
	}

	HBRUSH discBrush = ::CreateSolidBrush(fill);
	HPEN discPen = ::CreatePen(PS_SOLID, (invested || canBuy) ? 2 : 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, discBrush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, discPen);

	Utils::DrawEllipse(hdc, p, { r * 2.f, r * 2.f });

	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
	::DeleteObject(discBrush);
	::DeleteObject(discPen);

	const float iconScale = hub ? 1.15f : (def.nodeRadius / 14.f);
	SkillIconDrawer::Draw(hdc, def.icon, p, iconScale, iconColor);
=======
	const Vec2 pos = GetPos();
	const float radius = GetSize().x * 0.5f;

	const COLORREF border = IsHovered() || m_buyFlash > 0.f
		? RGB(255, 222, 95)
		: (unlocked ? RGB(155, 169, 190) : RGB(80, 90, 105));

	HBRUSH brush = ::CreateSolidBrush(GetFillColor());
	HPEN pen = ::CreatePen(PS_SOLID, IsHovered() ? 2 : 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	Utils::DrawEllipse(hdc, pos, GetSize());
	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(pen);
	::DeleteObject(brush);

	const COLORREF iconColor = unlocked ? RGB(235, 240, 250) : RGB(120, 128, 140);
	SkillIconDrawer::Draw(hdc, def.icon, pos, radius / 7.f, iconColor);

	const float frac = def.maxLevel > 0
		? static_cast<float>(lv) / static_cast<float>(def.maxLevel)
		: 0.f;
	if (frac > 0.f)
		DrawLevelRing(hdc, pos, radius + 3.f, frac, 2, RGB(255, 210, 90));
>>>>>>> Stashed changes
}
