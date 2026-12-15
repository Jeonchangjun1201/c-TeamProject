#include "pch.h"
#include "Game/World/AutoVolley.h"

AutoVolley::AutoVolley(const IStatReader& stats, const IFeatureFlags& features, IHitQueue& queue,
	const IMineralQuery& query, const ICamera& camera, std::function<Vec2()> anchor)
	: m_stats(stats), m_features(features), m_queue(queue), m_query(query),
	m_camera(camera), m_anchor(std::move(anchor))
{
	SetZOrder(2);
}

void AutoVolley::Launch(Vec2 origin)
{
	const auto target = m_query.Nearest(origin, 205.f);
	m_reload = 0.1f;
	if (!target) return;
	const float rate = m_stats.Get(StatId::FireRate);
	const int count = static_cast<int>(m_stats.Get(StatId::RicochetCount));
	const Vec2 aim = target->pos - origin;
	const float angle = std::atan2(aim.y, aim.x);
	int fired = 0;
	for (auto& drill : m_drills)
	{
		if (drill.life > 0.f) continue;
		const int offset = (fired % 2 ? 1 : -1) * ((fired + 1) / 2);
		drill = { origin, Vec2::FromAngle(angle + offset * 0.48f), {}, 3 + count, 1.25f };
		if (++fired == count) break;
	}
	m_reload = std::max(0.65f, 1.42f - rate * 0.065f);
}

void AutoVolley::Discharge(Vec2 origin)
{
	m_arc.clear();
	m_arc.push_back(origin);
	const int count = std::clamp(int(m_stats.Get(StatId::ChainCount)), 1, 8);
	for (int i = 0; i < count; ++i)
	{
		m_candidates.clear();
		const Vec2 start = m_arc.back();
		m_query.QueryCircle(start, i ? m_stats.Get(StatId::ChainRange) : 175.f, m_candidates);
		const MineralSample* best = nullptr;
		for (const auto& ore : m_candidates)
		{
			if (std::any_of(m_arc.begin(), m_arc.end(), [&](Vec2 p) {
				return (p - ore.pos).LengthSquared() < 1.f;
			})) continue;
			if (!best || (ore.pos - start).LengthSquared() < (best->pos - start).LengthSquared())
				best = &ore;
		}
		if (!best) break;
		m_arc.push_back(best->pos);
		m_queue.Push({ best->pos, best->handle, m_stats.Get(StatId::Damage) * 0.85f, HitSource::Chain, i });
	}
	m_flash = 0.16f;
	m_charge = m_arc.size() > 1 ? 1.65f - count * 0.09f : 0.15f;
}

void AutoVolley::FixedUpdate(float dt)
{
	const Vec2 origin = m_anchor();
	m_flash -= dt;
	if (m_stats.Get(StatId::RicochetCount) > 0.f && (m_reload -= dt) <= 0.f)
		Launch(origin);
	if (m_features.Has(FeatureId::ChainLightning) && (m_charge -= dt) <= 0.f)
		Discharge(origin);
	for (auto& drill : m_drills)
	{
		if (drill.life <= 0.f) continue;
		drill.life -= dt;
		drill.pos += drill.dir * (350.f * dt);
		const Vec2 delta = drill.pos - origin;
		if (std::abs(delta.x) > 270.f && delta.x * drill.dir.x > 0.f) drill.dir.x *= -1.f;
		if (std::abs(delta.y) > 134.f && delta.y * drill.dir.y > 0.f) drill.dir.y *= -1.f;
		const auto hit = m_query.Nearest(drill.pos, 5.f, drill.previous);
		if (!hit) continue;
		m_queue.Push({ hit->pos, hit->handle, m_stats.Get(StatId::Damage) * 0.62f, HitSource::Player });
		drill.previous = hit->handle;
		if (--drill.hits == 0) drill.life = 0.f;
		else if (auto next = m_query.Nearest(drill.pos, 108.f, drill.previous))
			drill.dir = (next->pos - drill.pos).Normalized();
	}
}

void AutoVolley::Render(HDC hdc)
{
	const int saved = ::SaveDC(hdc);
	::SelectObject(hdc, ::GetStockObject(DC_PEN));
	::SelectObject(hdc, ::GetStockObject(DC_BRUSH));
	for (const auto& drill : m_drills)
	{
		if (drill.life <= 0.f) continue;
		const Vec2 p = m_camera.WorldToScreen(drill.pos);
		const Vec2 side{ -drill.dir.y, drill.dir.x };
		::SetDCPenColor(hdc, RGB(45, 191, 166));
		Utils::DrawLine(hdc, p - drill.dir * 29.f, p);
		::SetDCBrushColor(hdc, RGB(72, 245, 186));
		::SetDCPenColor(hdc, RGB(210, 255, 236));
		const Vec2 a = p + drill.dir * 9.f, b = p - drill.dir * 6.f;
		POINT points[] = { { LONG(a.x), LONG(a.y) }, { LONG(b.x + side.x * 5), LONG(b.y + side.y * 5) },
			{ LONG(b.x - side.x * 5), LONG(b.y - side.y * 5) } };
		::Polygon(hdc, points, 3);
	}
	if (m_flash > 0.f)
	{
		for (size_t i = 1; i < m_arc.size(); ++i)
		{
			const Vec2 a = m_camera.WorldToScreen(m_arc[i - 1]);
			const Vec2 d = m_arc[i] - m_arc[i - 1];
			const Vec2 side = Vec2{ -d.y, d.x }.Normalized();
			Vec2 prev = a;
			for (int j = 1; j <= 6; ++j)
			{
				const float offset = j == 6 ? 0.f : (j % 2 ? 5.f : -4.f);
				const Vec2 end = a + d * (j / 6.f) + side * offset;
				::SetDCPenColor(hdc, RGB(75, 119, 255));
				Utils::DrawLine(hdc, prev + side, end + side);
				::SetDCPenColor(hdc, m_flash > 0.07f ? RGB(235, 255, 255) : RGB(100, 192, 255));
				Utils::DrawLine(hdc, prev, end);
				prev = end;
			}
		}
	}
	::RestoreDC(hdc, saved);
}
