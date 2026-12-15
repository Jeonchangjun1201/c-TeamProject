#include "pch.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

SkillTreeView::SkillTreeView(const UpgradeTree& tree, const IWallet& wallet)
	: m_tree(tree)
	, m_wallet(wallet)
{
	SetZOrder(0);
}

const UpgradeNodeView* SkillTreeView::FindHovered() const
{
	for (const UpgradeNodeView* node : m_nodes)
	{
		if (node != nullptr && node->IsHovered())
			return node;
	}
	return nullptr;
}

void SkillTreeView::Update()
{
	m_animTime += fDT;
}

void SkillTreeView::RenderConstellationBackdrop(HDC hdc) const
{
	const Vec2 center = SkillTreeLayout::Anchor();

	// Subtle starlight dust specks
	HBRUSH starDim = ::CreateSolidBrush(RGB(42, 50, 68));
	HBRUSH starBright = ::CreateSolidBrush(RGB(86, 102, 130));
	for (int i = 0; i < 42; ++i)
	{
		const int sx = (i * 173 + 47) % WINDOW_WIDTH;
		const int sy = (i * 97 + 29) % (WINDOW_HEIGHT - 36);
		RECT dot{ sx, sy, sx + ((i % 5 == 0) ? 2 : 1), sy + ((i % 5 == 0) ? 2 : 1) };
		::FillRect(hdc, &dot, (i % 4 == 0) ? starBright : starDim);
	}
	::DeleteObject(starDim);
	::DeleteObject(starBright);

	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));

	// Orbits come from the same SKILL_ORBIT_* values the node table uses.
	HPEN outerRimPen = ::CreatePen(PS_SOLID, 1, RGB(26, 33, 48));
	HPEN orbitPen = ::CreatePen(PS_SOLID, 1, RGB(38, 48, 68));
	HPEN innerPen = ::CreatePen(PS_SOLID, 1, RGB(68, 52, 54));
	HPEN sectorPen = ::CreatePen(PS_DOT, 1, RGB(34, 42, 58));

	HPEN oldPen = (HPEN)::SelectObject(hdc, outerRimPen);
	Utils::DrawEllipse(hdc, center, { SKILL_ORBIT_RIM * 2.f, SKILL_ORBIT_RIM * 2.f });

	::SelectObject(hdc, orbitPen);
	Utils::DrawEllipse(hdc, center, { SKILL_ORBIT_CRUST * 2.f, SKILL_ORBIT_CRUST * 2.f });
	Utils::DrawEllipse(hdc, center, { SKILL_ORBIT_MANTLE * 2.f, SKILL_ORBIT_MANTLE * 2.f });

	::SelectObject(hdc, innerPen);
	Utils::DrawEllipse(hdc, center, { SKILL_ORBIT_INNER * 2.f, SKILL_ORBIT_INNER * 2.f });

	::SelectObject(hdc, sectorPen);
	for (const SkillBranchDef& branch : SKILL_BRANCHES)
	{
		if (!branch.hasDivider)
			continue;
		const Vec2 d = Vec2::FromAngle(DegToRad(branch.dividerAngleDeg));
		Utils::DrawLine(hdc, center + d * 32.f, center + d * (SKILL_ORBIT_RIM + 8.f));
	}

	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(outerRimPen);
	::DeleteObject(orbitPen);
	::DeleteObject(innerPen);
	::DeleteObject(sectorPen);

	RenderSectorLabels(hdc);
}

void SkillTreeView::RenderSectorLabels(HDC hdc) const
{
	const auto nodes = SkillTreeLayout::CollectNodes();
	const Vec2 origin = SkillTreeLayout::Anchor();
	for (const SkillBranchDef& branch : SKILL_BRANCHES)
	{
		if (branch.sectorTitle == nullptr)
			continue;

		const float textW = std::max(72.f, static_cast<float>(::wcslen(branch.sectorTitle)) * 8.f);
		const Vec2 box{ textW, 16.f };
		const Vec2 dir = Vec2::FromAngle(DegToRad(branch.sectorAngleDeg));
		const Vec2 pos = SkillTreeLayout::PlaceBeyondNodes(
			origin, dir, SKILL_ORBIT_CRUST + 28.f, box, nodes);
		Utils::DrawTextColorBox(hdc, pos, box, branch.sectorTitle, RGB(190, 205, 225));
	}
}

void SkillTreeView::RenderConnections(HDC hdc) const
{
	HPEN lockedPen = ::CreatePen(PS_SOLID, 1, RGB(44, 52, 70));
	HPEN unlockedPen = ::CreatePen(PS_SOLID, 2, RGB(215, 228, 245));
	HPEN activeGlowPen = ::CreatePen(PS_SOLID, 5, RGB(110, 88, 16));
	HPEN activeGoldPen = ::CreatePen(PS_SOLID, 3, RGB(255, 218, 38));
	HBRUSH pulseGold = ::CreateSolidBrush(RGB(255, 245, 160));
	HBRUSH pulseWhite = ::CreateSolidBrush(RGB(230, 242, 255));

	HPEN oldPen = (HPEN)::SelectObject(hdc, lockedPen);
	const float flowT = std::fmod(m_animTime * 0.65f, 1.f);

	for (size_t i = 0; i < UPGRADE_COUNT; ++i)
	{
		const UpgradeDef& child = UPGRADE_TABLE[i];
		const bool childInvested = m_tree.GetLevel(child.id) > 0;

		for (int parentIdx : child.parents)
		{
			if (parentIdx < 0 || static_cast<size_t>(parentIdx) >= UPGRADE_COUNT)
				continue;

			const UpgradeDef& parent = UPGRADE_TABLE[static_cast<size_t>(parentIdx)];
			const bool parentInvested = m_tree.GetLevel(parent.id) > 0;
			const Vec2 from = SkillTreeLayout::NodePos(parent);
			const Vec2 to = SkillTreeLayout::NodePos(child);

			if (parentInvested && childInvested)
			{
				::SelectObject(hdc, activeGlowPen);
				Utils::DrawLine(hdc, from, to);
				::SelectObject(hdc, activeGoldPen);
				Utils::DrawLine(hdc, from, to);
			}
			else if (parentInvested)
			{
				::SelectObject(hdc, unlockedPen);
				Utils::DrawLine(hdc, from, to);
			}
			else
			{
				::SelectObject(hdc, lockedPen);
				Utils::DrawLine(hdc, from, to);
			}

			// Inward flowing energy pulse from outer parent toward inner child/Core
			if (parentInvested)
			{
				const Vec2 p = from + (to - from) * flowT;
				RECT dot{ static_cast<int>(p.x) - 2, static_cast<int>(p.y) - 2,
						  static_cast<int>(p.x) + 2, static_cast<int>(p.y) + 2 };
				::FillRect(hdc, &dot, childInvested ? pulseGold : pulseWhite);
			}
		}
	}

	::SelectObject(hdc, oldPen);
	::DeleteObject(lockedPen);
	::DeleteObject(unlockedPen);
	::DeleteObject(activeGlowPen);
	::DeleteObject(activeGoldPen);
	::DeleteObject(pulseGold);
	::DeleteObject(pulseWhite);
}

void SkillTreeView::RenderInfoPanel(HDC hdc) const
{
	const UpgradeDef& def = GetUpgradeDef(m_focusedId);
	const int lv = m_tree.GetLevel(m_focusedId);
	const bool unlocked = m_tree.IsUnlocked(m_focusedId);
	const bool maxed = m_tree.IsMaxed(m_focusedId);
	const bool canBuy = m_tree.CanBuy(m_focusedId, m_wallet);

	// Top-left Jedi Fallen Order style skill briefing block
	Utils::DrawTextColor(hdc, { 16.f, 14.f }, GetBranchName(def.branch), RGB(235, 240, 250));

	HPEN divPen = ::CreatePen(PS_SOLID, 1, RGB(155, 132, 92));
	HPEN oldPen = (HPEN)::SelectObject(hdc, divPen);
	Utils::DrawLine(hdc, { 16.f, 32.f }, { 210.f, 32.f });
	::SelectObject(hdc, oldPen);
	::DeleteObject(divPen);

	const std::wstring nameLine = std::format(L"{}   Lv.{}/{}", def.name, lv, def.maxLevel);
	Utils::DrawTextColor(hdc, { 16.f, 38.f }, nameLine, RGB(255, 222, 95));

	if (maxed)
	{
		Utils::DrawTextColor(hdc, { 16.f, 56.f }, L"MASTERED", RGB(130, 240, 165));
	}
	else if (unlocked)
	{
		const wchar_t* curName = L"ORE";
		if (def.currency == Currency::Crystal) curName = L"CRYSTAL";
		else if (def.currency == Currency::CoreShard) curName = L"CORE SHARD";
		const std::wstring costLine = std::format(L"COST: {} {}", m_tree.GetNextCost(m_focusedId), curName);
		Utils::DrawTextColor(hdc, { 16.f, 56.f }, costLine,
			canBuy ? RGB(255, 232, 130) : RGB(220, 105, 105));
	}
	else
	{
		Utils::DrawTextColor(hdc, { 16.f, 56.f }, L"LOCKED - Pierce outer node first", RGB(145, 155, 175));
	}

	// Description wrapped inside left panel width
	Utils::DrawTextColorBox(hdc, { 112.f, 92.f }, { 192.f, 38.f }, def.desc,
		RGB(190, 202, 220), DT_LEFT | DT_TOP | DT_WORDBREAK);
}

void SkillTreeView::RenderBottomWallet(HDC hdc) const
{
	// Bottom-center resource counter (matching Fallen Order bottom-center skill points area)
	const std::wstring resText = std::format(L"ORE: {}    CRYSTAL: {}    CORE SHARD: {}",
		m_wallet.Get(Currency::Ore),
		m_wallet.Get(Currency::Crystal),
		m_wallet.Get(Currency::CoreShard));
	const Vec2 anchor = SkillTreeLayout::Anchor();
	Utils::DrawTextColorBox(hdc, { anchor.x, 296.f }, { 340.f, 18.f }, resText, RGB(255, 225, 125));

	HPEN linePen = ::CreatePen(PS_SOLID, 1, RGB(95, 110, 135));
	HPEN oldPen = (HPEN)::SelectObject(hdc, linePen);
	Utils::DrawLine(hdc, { anchor.x - 95.f, 308.f }, { anchor.x + 95.f, 308.f });
	::SelectObject(hdc, oldPen);
	::DeleteObject(linePen);

	Utils::DrawTextColorBox(hdc, { anchor.x, 318.f }, { 220.f, 12.f },
		L"OUTER CRUST  >>>  CORE", RGB(105, 122, 148));
}

void SkillTreeView::Render(HDC hdc)
{
	if (const UpgradeNodeView* hovered = FindHovered())
		m_focusedId = hovered->GetUpgradeId();

	RenderConstellationBackdrop(hdc);
	RenderConnections(hdc);
	RenderInfoPanel(hdc);
	RenderBottomWallet(hdc);
}
