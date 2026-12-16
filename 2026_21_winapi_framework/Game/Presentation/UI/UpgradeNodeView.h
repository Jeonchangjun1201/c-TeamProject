#pragma once
#include <functional>
#include "Game/Data/UpgradeTable.h"
#include "Game/Domain/Wallet.h"
#include "Game/Domain/UpgradeTree.h"
#include "Game/Presentation/UI/UIElement.h"

class UpgradeNodeView final : public UIElement
{
public:
	UpgradeNodeView(
		UpgradeId id,
		const UpgradeTree& tree,
		const Wallet& wallet,
		std::function<void(UpgradeId)> onBuy);

	bool HitTest(Vec2 point) const override;
	void Update() override;
	void Render(HDC hdc) override;
	UpgradeId GetUpgradeId() const { return m_id; }

protected:
	void OnClick() override;

private:
	UpgradeId m_id;
	const UpgradeTree& m_tree;
	const Wallet& m_wallet;
	std::function<void(UpgradeId)> m_onBuy;
	static constexpr float m_radius = 10.f;
	float m_animTime = 0.f;
};
