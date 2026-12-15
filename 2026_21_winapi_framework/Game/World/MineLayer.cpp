#include "pch.h"
#include "Game/World/MineLayer.h"
#include <algorithm>

MineLayer::MineLayer(
	const IStatReader& stats,
	IHitQueue& hitQueue,
	const IMineralQuery& query,
	const ICamera& camera,
	std::function<Vec2()> getAnchorPos)
	: m_stats(stats)
	, m_hitQueue(hitQueue)
	, m_query(query)
	, m_camera(camera)
	, m_getAnchorPos(std::move(getAnchorPos))
{
	m_pen = ::CreatePen(PS_SOLID, 2, RGB(120, 255, 140));
	m_brush = ::CreateSolidBrush(RGB(70, 200, 100));
	m_blastPen = ::CreatePen(PS_SOLID, 1, RGB(180, 255, 160));
	m_mines.resize(8);
}

MineLayer::~MineLayer()
{
	if (m_pen) ::DeleteObject(m_pen);
	if (m_brush) ::DeleteObject(m_brush);
	if (m_blastPen) ::DeleteObject(m_blastPen);
}

void MineLayer::Explode(Mine& m)
{
	const float radius = std::max(30.f,
		m_stats.Get(StatId::FieldRadius) * 0.55f + m_stats.Get(StatId::AreaRadius) * 0.35f);
	const float dmg = m_stats.Get(StatId::Damage) * 1.1f;
	m_scratch.clear();
	m_query.QueryCircle(m.pos, radius, m_scratch);
	for (const MineralSample& s : m_scratch)
	{
		HitRequest req{};
		req.pos = s.pos;
		req.target = s.handle;
		req.damage = dmg;
		req.source = HitSource::Mine;
		m_hitQueue.Push(req);
	}
	m_blastPos = m.pos;
	m_blastRadius = radius;
	m_blastFlash = 0.25f;
	m.alive = false;
}

void MineLayer::DropMine()
{
	if (!m_getAnchorPos)
		return;

	const Vec2 pos = m_getAnchorPos();
	if ((pos - m_lastDrop).LengthSquared() < 28.f * 28.f)
		return;

	for (Mine& m : m_mines)
	{
		if (m.alive)
			continue;
		m.pos = pos;
		m.fuse = 1.35f;
		m.alive = true;
		m_lastDrop = pos;
		break;
	}
}

void MineLayer::FixedUpdate(float dt)
{
	if (m_blastFlash > 0.f)
		m_blastFlash -= dt;

	m_dropCd -= dt;
	if (m_dropCd <= 0.f)
	{
		m_dropCd = std::max(0.55f, 1.4f / std::max(0.5f, m_stats.Get(StatId::FireRate)));
		DropMine();
	}

	for (Mine& m : m_mines)
	{
		if (!m.alive)
			continue;

		m.fuse -= dt;

		// Contact trigger: ore inside small radius
		m_scratch.clear();
		m_query.QueryCircle(m.pos, 14.f, m_scratch);
		if (!m_scratch.empty() || m.fuse <= 0.f)
			Explode(m);
	}

	if (m_getAnchorPos)
		SetPos(m_getAnchorPos());
}

void MineLayer::Render(HDC hdc)
{
	if (m_blastFlash > 0.f && m_camera.IsVisible(m_blastPos, m_blastRadius + 8.f))
	{
		const Vec2 sc = m_camera.WorldToScreen(m_blastPos);
		const float t = m_blastFlash / 0.25f;
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_blastPen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
		Utils::DrawEllipse(hdc, sc, { m_blastRadius * t, m_blastRadius * t });
		::SelectObject(hdc, oldBrush);
		::SelectObject(hdc, oldPen);
	}

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_brush);
	for (const Mine& m : m_mines)
	{
		if (!m.alive || !m_camera.IsVisible(m.pos, 16.f))
			continue;
		const Vec2 sc = m_camera.WorldToScreen(m.pos);
		Utils::DrawEllipse(hdc, sc, { 5.f, 5.f });
		Utils::DrawLine(hdc, { sc.x - 4.f, sc.y }, { sc.x + 4.f, sc.y });
		Utils::DrawLine(hdc, { sc.x, sc.y - 4.f }, { sc.x, sc.y + 4.f });
	}
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
