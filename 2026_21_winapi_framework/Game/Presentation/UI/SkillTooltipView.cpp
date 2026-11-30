#include "pch.h"
#include "Game/Presentation/UI/SkillTooltipView.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

SkillTooltipView::SkillTooltipView(const SkillTreeView& tree, const UpgradeTree& upgrades, const IWallet& wallet)
	: m_tree(tree)
	, m_upgrades(upgrades)
	, m_wallet(wallet)
{
	SetZOrder(4);
}

void SkillTooltipView::Render(HDC hdc)
{
	const UpgradeNodeView* node = m_tree.FindHovered();
	if (node == nullptr)
		return;

	const UpgradeDef& def = GetUpgradeDef(node->GetUpgradeId());
	const int lv = m_upgrades.GetLevel(def.id);
	const bool unlocked = m_upgrades.IsUnlocked(def.id);
	const bool maxed = m_upgrades.IsMaxed(def.id);
	const bool canBuy = m_upgrades.CanBuy(def.id, m_wallet);

	const std::wstring levelText = !unlocked
		? L"LOCKED"
		: (maxed ? L"MAX" : std::format(L"{}/{}", lv, def.maxLevel));

	SIZE nameSize{};
	SIZE levelSize{};
	::GetTextExtentPoint32W(hdc, def.name, static_cast<int>(::wcslen(def.name)), &nameSize);
	::GetTextExtentPoint32W(hdc, levelText.c_str(), static_cast<int>(levelText.size()), &levelSize);

	const float textW = std::clamp(
		static_cast<float>(std::max(nameSize.cx, levelSize.cx)),
		36.f,
		156.f);
	const Vec2 box{ textW + 14.f, static_cast<float>(nameSize.cy + levelSize.cy) + 10.f };

	const auto nodes = SkillTreeLayout::CollectNodes();
	const Vec2 pos = SkillTreeLayout::PlaceTooltip(node->GetPos(), node->GetRadius(), box, nodes);

	const COLORREF border = maxed
		? RGB(255, 218, 38)
		: (unlocked ? RGB(186, 204, 224) : RGB(96, 108, 128));
	const COLORREF levelColor = !unlocked
		? RGB(150, 160, 178)
		: (maxed ? RGB(255, 222, 80) : (canBuy ? RGB(244, 248, 255) : RGB(176, 188, 206)));

	const RECT plate = Utils::MakeRect(pos, box);
	HBRUSH bg = ::CreateSolidBrush(RGB(12, 14, 22));
	HPEN pen = ::CreatePen(PS_SOLID, 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, bg);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	::RoundRect(hdc, plate.left, plate.top, plate.right, plate.bottom, 8, 8);
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
	::DeleteObject(bg);
	::DeleteObject(pen);

	const float nameY = pos.y - static_cast<float>(levelSize.cy) * 0.5f - 1.f;
	const float levelY = pos.y + static_cast<float>(nameSize.cy) * 0.5f + 1.f;
	Utils::DrawTextColorBox(
		hdc, { pos.x, nameY }, { textW, static_cast<float>(nameSize.cy) },
		def.name, RGB(236, 242, 250),
		DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
	Utils::DrawTextColorBox(
		hdc, { pos.x, levelY }, { textW, static_cast<float>(levelSize.cy) },
		levelText, levelColor,
		DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}
