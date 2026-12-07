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
	// 표의 반지름/각도로 화면 좌표를 정한다. 크기는 지름이라 반지름의 2배
	SetPos(SkillTreeLayout::NodePos(GetUpgradeDef(id)));
	SetSize({ SKILL_NODE_RADIUS * 2.f, SKILL_NODE_RADIUS * 2.f });
	SetZOrder(2);
}

bool UpgradeNodeView::HitTest(Vec2 point) const
{
	constexpr float CLICK_PADDING = 6.f; // 보이는 원보다 클릭 범위를 조금 넓힌다
	const float hitRadius = SKILL_NODE_RADIUS + CLICK_PADDING;
	return (point - GetPos()).LengthSquared() <= hitRadius * hitRadius;
}

// 살 수 있으면 초록, 열리기만 했으면 파랑, 잠겨 있으면 회색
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
	const COLORREF border = IsHovered() ? RGB(255, 222, 95) : RGB(155, 169, 190);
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
