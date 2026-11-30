#include "pch.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

UpgradeNodeView::UpgradeNodeView(
	UpgradeId id,
	const UpgradeTree& tree,
	const IWallet& wallet,
	std::function<void(UpgradeId)> onBuy)
	: m_id(id)
	, m_tree(tree)
	, m_wallet(wallet)
	, m_onBuy(std::move(onBuy))
{
	const UpgradeDef& def = GetUpgradeDef(id);
	SetPos({ def.uiX, def.uiY });
	SetSize({ 74.f, 40.f });
	SetZOrder(2);
}

void UpgradeNodeView::OnClick()
{
	if (m_onBuy)
		m_onBuy(m_id);
}

void UpgradeNodeView::Render(HDC hdc)
{
	const UpgradeDef& def = GetUpgradeDef(m_id);
	const int lv = m_tree.GetLevel(m_id);
	const bool unlocked = m_tree.IsUnlocked(m_id);
	const bool maxed = m_tree.IsMaxed(m_id);
	const bool canBuy = m_tree.CanBuy(m_id, m_wallet);

	COLORREF fill = RGB(28, 32, 42);
	COLORREF border = RGB(75, 82, 98);
	if (maxed)
	{
		fill = RGB(52, 86, 62);
		border = RGB(130, 235, 165);
	}
	else if (canBuy)
	{
		fill = IsHovered() ? RGB(66, 108, 148) : RGB(44, 74, 108);
		border = RGB(255, 220, 115);
	}
	else if (unlocked)
	{
		fill = IsHovered() ? RGB(48, 52, 66) : RGB(36, 40, 52);
		border = RGB(125, 135, 155);
	}

	HBRUSH brush = ::CreateSolidBrush(fill);
	HPEN pen = ::CreatePen(PS_SOLID, IsHovered() ? 2 : 1, border);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);

	Utils::DrawRect(hdc, GetPos(), GetSize());

	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
	::DeleteObject(brush);
	::DeleteObject(pen);

	const Vec2 p = GetPos();
	const COLORREF titleColor = unlocked ? RGB(240, 245, 255) : RGB(110, 115, 128);
	Utils::DrawTextColorBox(hdc, { p.x, p.y - 10.f }, { 70.f, 14.f }, def.name, titleColor);

	const std::wstring lvText = std::format(L"Lv.{}/{}", lv, def.maxLevel);
	Utils::DrawTextColorBox(hdc, { p.x, p.y + 1.f }, { 70.f, 12.f }, lvText,
		maxed ? RGB(150, 245, 175) : RGB(195, 205, 220));

	if (maxed)
	{
		Utils::DrawTextColorBox(hdc, { p.x, p.y + 12.f }, { 70.f, 12.f }, L"MAX", RGB(150, 245, 175));
	}
	else if (unlocked)
	{
		const wchar_t* sym = (def.currency == Currency::Crystal) ? L"C" : L"O";
		const std::wstring costText = std::format(L"{}{}", m_tree.GetNextCost(m_id), sym);
		Utils::DrawTextColorBox(hdc, { p.x, p.y + 12.f }, { 70.f, 12.f }, costText,
			canBuy ? RGB(255, 225, 110) : RGB(180, 105, 105));
	}
	else
	{
		Utils::DrawTextColorBox(hdc, { p.x, p.y + 12.f }, { 70.f, 12.f }, L"LOCKED", RGB(100, 105, 115));
	}
}
