#include "pch.h"
#include "Game/World/FlameField.h"
#include <algorithm>

FlameField::FlameField(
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
	m_pen = ::CreatePen(PS_SOLID, 1, RGB(255, 140, 60));
}

FlameField::~FlameField()
{
	if (m_pen) ::DeleteObject(m_pen);
}

void FlameField::FixedUpdate(float dt)
{
	if (!m_getAnchorPos)
		return;

	const Vec2 anchor = m_getAnchorPos();
	SetPos(anchor);

	m_pulseCooldown -= dt;
	if (m_pulseLife > 0.f)
		m_pulseLife -= dt;

	if (m_ticksLeft > 0)
	{
		m_tickTimer -= dt;
		if (m_tickTimer <= 0.f)
		{
			m_tickTimer = 0.22f;
			--m_ticksLeft;
			const float dmg = m_stats.Get(StatId::Damage) * 0.35f;
			m_scratch.clear();
			m_query.QueryCircle(anchor, m_activeRadius, m_scratch);
			for (const MineralSample& s : m_scratch)
			{
				HitRequest req{};
				req.pos = s.pos;
				req.target = s.handle;
				req.damage = dmg;
				req.source = HitSource::Flame;
				m_hitQueue.Push(req);
			}
		}
		return;
	}

	if (m_pulseCooldown > 0.f)
		return;

	m_pulseCooldown = std::max(0.55f, 1.35f / std::max(0.5f, m_stats.Get(StatId::FireRate)));
	m_activeRadius = std::max(28.f, m_stats.Get(StatId::FieldRadius));
	m_ticksLeft = 4;
	m_tickTimer = 0.f;
	m_pulseLife = 0.95f;
}

void FlameField::Render(HDC hdc)
{
	if (m_pulseLife <= 0.f || !m_getAnchorPos)
		return;

	const Vec2 anchor = m_getAnchorPos();
	if (!m_camera.IsVisible(anchor, m_activeRadius + 8.f))
		return;

	const Vec2 sc = m_camera.WorldToScreen(anchor);
	const float alpha = std::clamp(m_pulseLife / 0.95f, 0.2f, 1.f);
	const float r = m_activeRadius * (0.75f + 0.25f * alpha);
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(HOLLOW_BRUSH));
	Utils::DrawEllipse(hdc, sc, { r, r });
	Utils::DrawEllipse(hdc, sc, { r * 0.55f, r * 0.55f });
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
