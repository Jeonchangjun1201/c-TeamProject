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
	SetPos(SkillTreeLayout::NodePos(GetUpgradeDef(id)));
	SetSize({ SKILL_NODE_RADIUS * 2.f, SKILL_NODE_RADIUS * 2.f });
	SetZOrder(2);
}

COLORREF UpgradeNodeView::GetFillColor() const
{
	const COLORREF canBuyColor = RGB(42, 118, 86);   // 초록 — 구매 가능
	const COLORREF unlockedColor = RGB(55, 91, 130); // 파란 — 해금됨 (돈 부족·만렙 등)
	const COLORREF lockedColor = RGB(48, 54, 66);    // 회색 — 잠김

	if (m_tree.CanBuy(m_id, m_wallet))
		return canBuyColor;
	if (m_tree.IsUnlocked(m_id))
		return unlockedColor;
	return lockedColor;
}

void UpgradeNodeView::OnClick()
{
	if (m_onBuy)
		m_onBuy(m_id);//무명함수로 현재 id의 노드를 구매했음을 전달
}

void UpgradeNodeView::Render(HDC hdc)
{
	const COLORREF border = IsHovered() ? RGB(255, 222, 95) : RGB(155, 169, 190); //호버 여부에 따라서 테두리 색 변경
	HBRUSH brush = ::CreateSolidBrush(GetFillColor());
	HPEN pen = ::CreatePen(PS_SOLID, 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(pen);
	::DeleteObject(brush);

	const auto label = std::format(L"{}/{}", m_tree.GetLevel(m_id), GetUpgradeDef(m_id).maxLevel);
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), label, RGB(255, 255, 255));
}
