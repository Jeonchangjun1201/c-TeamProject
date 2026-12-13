#include "pch.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"

namespace
{
	COLORREF FadeRgb(COLORREF color, float alpha)
	{
		const float a = (alpha < 0.f) ? 0.f : (alpha > 1.f ? 1.f : alpha);
		return RGB(
			static_cast<int>(GetRValue(color) * a),
			static_cast<int>(GetGValue(color) * a),
			static_cast<int>(GetBValue(color) * a));
	}
}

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
	SetPos(SkillTreeLayout::NodePos(GetUpgradeDef(id)));
	SetSize({ SKILL_NODE_RADIUS * 2.f, SKILL_NODE_RADIUS * 2.f });
	SetZOrder(2);
}

COLORREF UpgradeNodeView::GetFillColor() const
{
	if (m_tree.CanBuy(m_id, m_wallet))
		return RGB(42, 118, 86);
	if (m_tree.IsUnlocked(m_id))
		return RGB(55, 91, 130);
	return RGB(48, 54, 66);
}

void UpgradeNodeView::OnClick()
{
	if (m_onBuy)
		m_onBuy(m_id);
}

void UpgradeNodeView::Render(HDC hdc)
{
	const float alpha = GetAlpha();
	if (alpha <= 0.02f)
		return;

	const COLORREF border = IsHovered() ? RGB(255, 222, 95) : RGB(155, 169, 190);
	HBRUSH brush = ::CreateSolidBrush(FadeRgb(GetFillColor(), alpha));
	HPEN pen = ::CreatePen(PS_SOLID, 1, FadeRgb(border, alpha));
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(pen);
	::DeleteObject(brush);

	const auto label = std::format(L"{}/{}", m_tree.GetLevel(m_id), GetUpgradeDef(m_id).maxLevel);
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), label, FadeRgb(RGB(255, 255, 255), alpha));
}
