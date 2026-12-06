#include "pch.h"
#include "Game/Presentation/UI/SkillTreeView.h"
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

void SkillTreeView::Update()
{
	if (const UpgradeNodeView* hovered = FindHovered())
		m_focusedId = hovered->GetUpgradeId();
}

void SkillTreeView::RenderConnections(HDC hdc) const
{
	HPEN pen = ::CreatePen(PS_SOLID, 1, RGB(95, 110, 135));
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);

	for (const UpgradeDef& child : UPGRADE_TABLE)
	{
		if (!IsMiningUpgrade(child.id))
			continue;

		for (int parentIndex : child.parents)
		{
			if (parentIndex < 0 || static_cast<size_t>(parentIndex) >= UPGRADE_COUNT)
				continue;

			const UpgradeDef& parent = UPGRADE_TABLE[parentIndex];
			Utils::DrawLine(hdc, SkillTreeLayout::NodePos(parent), SkillTreeLayout::NodePos(child));
		}
	}

	::SelectObject(hdc, oldPen);
	::DeleteObject(pen);
}

void SkillTreeView::RenderInfoPanel(HDC hdc) const
{
	const UpgradeDef& def = GetUpgradeDef(m_focusedId);
	const int level = m_tree.GetLevel(m_focusedId);
	const auto levelText = std::format(L"Level {}/{}", level, def.maxLevel);

	std::wstring status = L"Locked";
	if (m_tree.IsMaxed(m_focusedId))
	{
		status = L"Max level";
	}
	else if (m_tree.IsUnlocked(m_focusedId))
	{
		const wchar_t* curName = L"ORE";
		if (def.currency == Currency::Crystal) curName = L"CRYSTAL";
		else if (def.currency == Currency::CoreShard) curName = L"CORE SHARD";
		status = std::format(L"Cost: {} {}", m_tree.GetNextCost(m_focusedId), curName);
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
	RenderConnections(hdc);
	RenderInfoPanel(hdc);
	RenderBottomWallet(hdc);
}
