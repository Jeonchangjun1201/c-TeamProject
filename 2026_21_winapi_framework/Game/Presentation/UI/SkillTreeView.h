#pragma once
#include <vector>
#include "Object.h"
#include "Game/Data/UpgradeTable.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Domain/UpgradeTree.h"

class UpgradeNodeView;

class SkillTreeView final : public Object
{
public:
	SkillTreeView(const UpgradeTree& tree, const IWallet& wallet);

	void TrackNode(const UpgradeNodeView* node) { m_nodes.push_back(node); }
	const UpgradeNodeView* FindHovered() const;
	void Update() override;
	void Render(HDC hdc) override;

private:
	void RenderConstellationBackdrop(HDC hdc) const;
	void RenderSectorLabels(HDC hdc) const;
	void RenderConnections(HDC hdc) const;
	void RenderInfoPanel(HDC hdc) const;
	void RenderDock(HDC hdc) const;
	void RenderBottomWallet(HDC hdc) const;

	const UpgradeTree& m_tree;
	const IWallet& m_wallet;
	std::vector<const UpgradeNodeView*> m_nodes;
	UpgradeId m_focusedId = UpgradeId::DrillPower;
	float m_animTime = 0.f;
};
