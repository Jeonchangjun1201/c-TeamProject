#include "pch.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Data/UpgradeTable.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

SkillTreeView::SkillTreeView(const UpgradeTree& tree, const IWallet& wallet)
	: m_tree(tree)
	, m_wallet(wallet)
{
	SetZOrder(0);
}

void SkillTreeView::Render(HDC hdc)
{
	HPEN lockedPen = ::CreatePen(PS_SOLID, 1, RGB(65, 72, 86));
	HPEN unlockedPen = ::CreatePen(PS_SOLID, 2, RGB(125, 195, 245));
	HPEN oldPen = (HPEN)::SelectObject(hdc, lockedPen);

	for (size_t i = 0; i < UPGRADE_COUNT; ++i)
	{
		const UpgradeDef& def = UPGRADE_TABLE[i];
		if (def.parentIndex < 0)
			continue;
		const UpgradeDef& parent = UPGRADE_TABLE[static_cast<size_t>(def.parentIndex)];
		const bool unlocked = m_tree.IsUnlocked(def.id);
		::SelectObject(hdc, unlocked ? unlockedPen : lockedPen);
		Utils::DrawLine(hdc, { parent.uiX, parent.uiY }, { def.uiX, def.uiY });
	}

	::SelectObject(hdc, oldPen);
	::DeleteObject(lockedPen);
	::DeleteObject(unlockedPen);

	// Tooltip bar for hovered node
	for (const UpgradeNodeView* node : m_nodes)
	{
		if (node && node->IsHovered())
		{
			const UpgradeDef& def = GetUpgradeDef(node->GetUpgradeId());
			const wchar_t* curName = (def.currency == Currency::Crystal) ? L"Crystal" : L"Ore";
			const std::wstring tip = m_tree.IsMaxed(def.id)
				? std::format(L"{}: {}  [MAX LEVEL]", def.name, def.desc)
				: std::format(L"{}: {}  |  Cost: {} {}", def.name, def.desc, m_tree.GetNextCost(def.id), curName);
			Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH * 0.5f, 286.f }, { 600.f, 18.f }, tip, RGB(255, 232, 150));
			break;
		}
	}
}
