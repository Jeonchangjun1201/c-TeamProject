#include "pch.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Data/CurrencyTable.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

SkillTreeView::SkillTreeView(const UpgradeTree& tree, const IWallet& wallet)
	: m_tree(tree)
	, m_wallet(wallet)
{
	SetZOrder(0);
}

const UpgradeNodeView* SkillTreeView::FindHovered() const
{
	const Vec2 mouse = Input::GetMousePos();
	for (const UpgradeNodeView* node : m_nodes)
	{
		if (node != nullptr && node->IsEnabled() && node->HitTest(mouse))
			return node;
	}
	return nullptr;
}

// 마우스가 올라간 노드가 왼쪽 정보창에 표시된다. 없으면 직전 스킬을 유지한다
void SkillTreeView::Update()
{
	if (const UpgradeNodeView* hovered = FindHovered())
		m_focusedId = hovered->GetUpgradeId();
}

void SkillTreeView::RenderOrbits(HDC hdc) const
{
	const Vec2 center = SkillTreeLayout::Anchor();
	HPEN pen = ::CreatePen(PS_SOLID, 1, RGB(52, 64, 86));
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));

	const float radii[] = {
		SKILL_ORBIT_INNER,
		SKILL_ORBIT_MANTLE,
		SKILL_ORBIT_CRUST,
		SKILL_ORBIT_RIM,
	};
	for (float radius : radii)
		Utils::DrawEllipse(hdc, center, { radius * 2.f, radius * 2.f }); // size는 지름이라 반지름의 2배

	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(pen);
}

void SkillTreeView::RenderConnections(HDC hdc) const
{
	HPEN pen = ::CreatePen(PS_SOLID, 1, RGB(95, 110, 135));
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);

	// 선행 스킬이 있는 노드만, 부모 위치에서 자식 위치로 선을 긋는다
	for (const UpgradeDef& child : UPGRADE_TABLE)
	{
		if (!HasParent(child))
			continue;

		const UpgradeDef& parent = GetUpgradeDef(child.parent);
		Utils::DrawLine(hdc, SkillTreeLayout::NodePos(parent), SkillTreeLayout::NodePos(child));
	}

	::SelectObject(hdc, oldPen);
	::DeleteObject(pen);
}

void SkillTreeView::RenderInfoPanel(HDC hdc) const
{
	const UpgradeDef& def = GetUpgradeDef(m_focusedId);
	const int level = m_tree.GetLevel(m_focusedId);
	const auto levelText = std::format(L"Level {}/{}", level, def.maxLevel);

	// 만렙이면 Max level, 열렸으면 다음 비용, 아니면 Locked
	std::wstring status = L"Locked";
	if (m_tree.IsMaxed(m_focusedId))
	{
		status = L"Max level";
	}
	else if (m_tree.IsUnlocked(m_focusedId))
	{
		status = std::format(L"Cost: {} {}", m_tree.GetNextCost(m_focusedId), GetCurrencyDef(def.currency).name);
	}
	Utils::DrawTextColor(hdc, { 16.f, 16.f }, def.name, RGB(255, 222, 95));
	Utils::DrawTextColor(hdc, { 16.f, 34.f }, levelText, RGB(220, 230, 245));
	Utils::DrawTextColor(hdc, { 16.f, 52.f }, status, RGB(220, 230, 245));
}

void SkillTreeView::RenderBottomWallet(HDC hdc) const
{
	const std::wstring resText = std::format(L"ORE: {}    CRYSTAL: {}",
		m_wallet.Get(Currency::Ore),
		m_wallet.Get(Currency::Crystal));
	const Vec2 anchor = SkillTreeLayout::Anchor();
	Utils::DrawTextColorBox(hdc, { anchor.x, 296.f }, { 340.f, 18.f }, resText, RGB(255, 225, 125));

}

void SkillTreeView::Render(HDC hdc)
{
	RenderOrbits(hdc);
	RenderConnections(hdc);
	RenderInfoPanel(hdc);
	RenderBottomWallet(hdc);
}
