#pragma once
#include <functional>
#include "Game/Data/UpgradeTable.h"
#include "Game/Domain/Interfaces.h"
#include "Game/Domain/UpgradeTree.h"
#include "Game/Presentation/UI/UIElement.h"

class UpgradeNodeView final : public UIElement
{
public:
	UpgradeNodeView(
		UpgradeId id,
		const UpgradeTree& tree,
		const IWallet& wallet,
		std::function<void(UpgradeId)> onBuy);

	bool HitTest(Vec2 point) const override;
	void Render(HDC hdc) override;
	UpgradeId GetUpgradeId() const { return m_id; }

protected:
	void OnClick() override;

private:
	COLORREF GetFillColor() const;

	UpgradeId m_id;
	const UpgradeTree& m_tree;
	const IWallet& m_wallet;
	std::function<void(UpgradeId)> m_onBuy;
};
