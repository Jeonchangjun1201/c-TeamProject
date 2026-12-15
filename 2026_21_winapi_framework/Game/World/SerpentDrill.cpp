#include "pch.h"
#include "Game/World/SerpentDrill.h"

SerpentDrill::SerpentDrill(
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
	SetZOrder(1);
	m_bodyPen = ::CreatePen(PS_SOLID, 4, RGB(90, 240, 170));
	m_headBrush = ::CreateSolidBrush(RGB(70, 230, 150));
	m_segBrush = ::CreateSolidBrush(RGB(50, 190, 130));
}

SerpentDrill::~SerpentDrill()
{
	if (m_bodyPen) ::DeleteObject(m_bodyPen);
	if (m_headBrush) ::DeleteObject(m_headBrush);
	if (m_segBrush) ::DeleteObject(m_segBrush);
}

void SerpentDrill::FixedUpdate(float dt)
{
	if (!m_getAnchorPos)
		return;

	const Vec2 headTarget = m_getAnchorPos();
	m_active = std::clamp(static_cast<int>(m_stats.Get(StatId::SerpentLength)), 3, MAX_SEGMENTS);

	if (!m_initialized)
	{
		for (int i = 0; i < MAX_SEGMENTS; ++i)
			m_segments[i] = headTarget;
		m_initialized = true;
	}

	m_segments[0] = headTarget;
	const float spacing = 12.f;
	for (int i = 1; i < m_active; ++i)
	{
		Vec2 delta = m_segments[i] - m_segments[i - 1];
		float len = delta.Length();
		if (len < 0.001f)
		{
			m_segments[i] = m_segments[i - 1] + Vec2{ 0.f, spacing };
			continue;
		}
		if (len > spacing)
			m_segments[i] = m_segments[i - 1] + delta * (spacing / len);
		else
			m_segments[i] += (m_segments[i - 1] + delta.Normalized() * spacing - m_segments[i]) * std::min(1.f, 8.f * dt);
	}

	if (m_hitCooldown > 0.f)
	{
		m_hitCooldown -= dt;
		return;
	}

	const float dmg = m_stats.Get(StatId::Damage) * 0.32f;
	bool hitAny = false;
	for (int i = 0; i < m_active; ++i)
	{
		auto nearest = m_query.Nearest(m_segments[i], 11.f);
		if (!nearest)
			continue;
		HitRequest req{};
		req.pos = nearest->pos;
		req.target = nearest->handle;
		req.damage = dmg;
		req.source = HitSource::Serpent;
		m_hitQueue.Push(req);
		hitAny = true;
	}
	if (hitAny)
		m_hitCooldown = 0.07f;
}

void SerpentDrill::Render(HDC hdc)
{
	if (!m_initialized || m_active < 2)
		return;

	HPEN oldPen = (HPEN)::SelectObject(hdc, m_bodyPen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_segBrush);
	for (int i = 1; i < m_active; ++i)
	{
		if (!m_camera.IsVisible(m_segments[i], 24.f) && !m_camera.IsVisible(m_segments[i - 1], 24.f))
			continue;
		Utils::DrawLine(hdc,
			m_camera.WorldToScreen(m_segments[i - 1]),
			m_camera.WorldToScreen(m_segments[i]));
		Utils::DrawEllipse(hdc, m_camera.WorldToScreen(m_segments[i]), { 7.f, 7.f });
	}
	::SelectObject(hdc, m_headBrush);
	if (m_camera.IsVisible(m_segments[0], 18.f))
		Utils::DrawEllipse(hdc, m_camera.WorldToScreen(m_segments[0]), { 14.f, 14.f });
	::SelectObject(hdc, oldBrush);
	::SelectObject(hdc, oldPen);
}
