#include "pch.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"

UpgradeNodeView::UpgradeNodeView(
	UpgradeId id,
	const UpgradeTree& tree,
	const IWallet& wallet,
	std::function<void(UpgradeId)> onBuy)
	: m_id(id)
	, m_tree(tree)
	, m_wallet(wallet)
	, m_onBuy(std::move(onBuy))
{
	const UpgradeDef& def = GetUpgradeDef(id);
	m_radius = def.nodeRadius;
	SetPos(SkillTreeLayout::NodePos(def));
	SetSize({ m_radius * 2.f, m_radius * 2.f });
	SetZOrder(2);
}

bool UpgradeNodeView::HitTest(Vec2 point) const
{
	const float hitR = m_radius + 6.f;
	return (point - GetPos()).LengthSquared() <= hitR * hitR;
}

void UpgradeNodeView::OnClick()
{
	if (m_onBuy)
		m_onBuy(m_id);
}

void UpgradeNodeView::Render(HDC hdc)
{
	const UpgradeDef& def = GetUpgradeDef(m_id);
	const int level = m_tree.GetLevel(m_id);
	COLORREF fill = RGB(48, 54, 66);
	if (m_tree.IsUnlocked(m_id))
		fill = RGB(55, 91, 130);
	if (m_tree.CanBuy(m_id, m_wallet))
		fill = RGB(42, 118, 86);

	const COLORREF border = IsHovered() ? RGB(255, 222, 95) : RGB(155, 169, 190);
	HBRUSH brush = ::CreateSolidBrush(fill);
	HPEN pen = ::CreatePen(PS_SOLID, 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(pen);
	::DeleteObject(brush);

	const auto label = std::format(L"{}/{}", level, def.maxLevel);
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), label, RGB(255, 255, 255));
}
