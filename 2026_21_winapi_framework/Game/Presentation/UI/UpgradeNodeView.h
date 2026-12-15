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
		std::function<bool(UpgradeId)> onBuy);

<<<<<<< Updated upstream
	bool HitTest(Vec2 point) const override;
=======
>>>>>>> Stashed changes
	void Update() override;
	void Render(HDC hdc) override;
	UpgradeId GetUpgradeId() const { return m_id; }
	float GetRadius() const { return m_radius; }

protected:
	void OnClick() override;

private:
	UpgradeId m_id;
	const UpgradeTree& m_tree;
	const IWallet& m_wallet;
<<<<<<< Updated upstream
	std::function<void(UpgradeId)> m_onBuy;
	float m_radius = 14.f;
	float m_animTime = 0.f;
=======
	std::function<bool(UpgradeId)> m_onBuy;
	float m_buyFlash = 0.f;
	Vec2 m_baseSize{};
>>>>>>> Stashed changes
};
