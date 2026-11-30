#pragma once
#include "Object.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Domain/UpgradeTree.h"

class SkillTreeView;

// Draws the hovered node's level above the constellation. Not a UIElement, so it does not take clicks.
class SkillTooltipView final : public Object
{
public:
	SkillTooltipView(const SkillTreeView& tree, const UpgradeTree& upgrades, const IWallet& wallet);
	void Render(HDC hdc) override;

private:
	const SkillTreeView& m_tree;
	const UpgradeTree& m_upgrades;
	const IWallet& m_wallet;
};
