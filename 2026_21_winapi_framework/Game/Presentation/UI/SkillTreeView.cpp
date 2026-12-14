#include "pch.h"
#include "Game/Presentation/UI/SkillTreeView.h"
#include "Game/Presentation/UI/SkillTreeLayout.h"
#include "Game/Presentation/UI/UpgradeNodeView.h"

SkillTreeView::SkillTreeView(const UpgradeTree& tree, const IWallet& wallet)
	: m_tree(tree)
	, m_wallet(wallet)
{
	SetZOrder(0); // 노드(2)·버튼(3)보다 아래 — 궤도/선이 노드 밑에 깔림
}

// TrackNode로 등록된 노드를 돌며, 마우스가 올라간(HitTest) 활성 노드를 찾는다
const UpgradeNodeView* SkillTreeView::FindHovered() const
{
	const Vec2 mouse = Input::GetMousePos();
	for (const UpgradeNodeView* node : m_nodes)
	{
		if (node != nullptr && node->IsEnabled() && node->HitTest(mouse))
			return node;
	}
	return nullptr;
}

void SkillTreeView::Update()
{
	// 호버 중인 노드가 있으면 정보창(m_focusedId)만 그 스킬 ID로 바꿈
	// 눌렀는지와 무관 — 올리기만 해도 왼쪽 설명이 바뀜
	if (const UpgradeNodeView* hovered = FindHovered())
		m_focusedId = hovered->GetUpgradeId();
}

// 스킬 계층을 보여 주는 동심원 궤도 4개
void SkillTreeView::RenderOrbits(HDC hdc) const
{
	const Vec2 center = SkillTreeLayout::Anchor();
	HPEN pen = ::CreatePen(PS_SOLID, 1, RGB(52, 64, 86));
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	GDISelector hollow(hdc, BrushType::Hollow); // 채우기 없이 테두리만

	const float radii[] = {
		SKILL_ORBIT_INNER,
		SKILL_ORBIT_MANTLE,
		SKILL_ORBIT_CRUST,
		SKILL_ORBIT_RIM,
	};
	for (float radius : radii)
		Utils::DrawEllipse(hdc, center, { radius * 2.f, radius * 2.f }); // 반지름 -> 지름

	::SelectObject(hdc, oldPen);
	::DeleteObject(pen);
}

// 부모 -> 자식 노드를 선으로 이음 (선행 스킬 관계)
void SkillTreeView::RenderConnections(HDC hdc) const
{
	HPEN pen = ::CreatePen(PS_SOLID, 1, RGB(95, 110, 135));
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);

	for (const UpgradeDef& child : UPGRADE_TABLE)
	{
		if (!HasParent(child))
			continue; // 루트 스킬은 선 없음

		const UpgradeDef& parent = GetUpgradeDef(child.parent);
		Utils::DrawLine(hdc, SkillTreeLayout::NodePos(parent), SkillTreeLayout::NodePos(child));
	}

	::SelectObject(hdc, oldPen);
	::DeleteObject(pen);
}

// 왼쪽 위: 포커스 스킬 이름 / 레벨 / 잠김·가격·만렙
void SkillTreeView::RenderInfoPanel(HDC hdc) const
{
	const UpgradeDef& def = GetUpgradeDef(m_focusedId);
	const int level = m_tree.GetLevel(m_focusedId);
	const auto levelText = std::format(L"Level {}/{}", level, def.maxLevel);

	std::wstring status = L"Locked";
	if (m_tree.IsMaxed(m_focusedId))
	{
		status = L"Max level";
	}
	else if (m_tree.IsUnlocked(m_focusedId))
	{
		status = std::format(L"Cost: {} Money", m_tree.GetNextCost(m_focusedId));
	}

	Utils::DrawTextColor(hdc, { 16.f, 16.f }, def.name, RGB(255, 222, 95));
	Utils::DrawTextColor(hdc, { 16.f, 34.f }, levelText, RGB(220, 230, 245));
	Utils::DrawTextColor(hdc, { 16.f, 52.f }, status, RGB(220, 230, 245));
}

// 트리 아래쪽: 현재 보유 머니
void SkillTreeView::RenderBottomWallet(HDC hdc) const
{
	const std::wstring resText = std::format(L"Money: {}", m_wallet.GetMoney());
	const Vec2 anchor = SkillTreeLayout::Anchor();
	Utils::DrawTextColorBox(hdc, { anchor.x, 296.f }, { 340.f, 18.f }, resText, RGB(255, 225, 125));// 트리 아래쪽이기에 트리의 중심점을 구해서 그 좌표의 x 값을 기준으로 그림
}

void SkillTreeView::Render(HDC hdc)
{
	// 아래부터: 궤도 - 연결선 - 정보창 - 머니 (노드는 별도 UpgradeNodeView가 그려줌)
	RenderOrbits(hdc);
	RenderConnections(hdc);
	RenderInfoPanel(hdc);
	RenderBottomWallet(hdc);
}
