#pragma once
#include <vector>
#include "Object.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Domain/UpgradeTree.h"

class UpgradeNodeView;

class SkillTreeView final : public Object
{
public:
	SkillTreeView(const UpgradeTree& tree, const IWallet& wallet);

	void TrackNode(const UpgradeNodeView* node) { m_nodes.push_back(node); }
	void Render(HDC hdc) override;

private:
	const UpgradeTree& m_tree;
	const IWallet& m_wallet;
	std::vector<const UpgradeNodeView*> m_nodes;
};
