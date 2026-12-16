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
	SkillTreeView(const UpgradeTree& tree, const IWallet& wallet, uint32_t cores);
	void ShowPage(int page);

	void TrackNode(UpgradeNodeView* node) { m_nodes.push_back(node); }
	const UpgradeNodeView* FindHovered() const;
	void Update() override;
	void Render(HDC hdc) override;

private:
	void RenderConnections(HDC hdc) const;
	void RenderInfoPanel(HDC hdc) const;
	void RenderWallet(HDC hdc) const;

private:
	const UpgradeTree& m_tree;
	const IWallet& m_wallet;
	std::vector<UpgradeNodeView*> m_nodes;
	UpgradeId m_focusedId = UpgradeId::DrillPower;
	uint32_t m_cores;
	int m_page = 0;
};
