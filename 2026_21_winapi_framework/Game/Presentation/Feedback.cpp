#include "pch.h"
#include "Game/Presentation/Feedback.h"
#include "Core.h"
#include "SoundManager.h"

Feedback::Feedback(Signal<const KillEvent&>& onKill)
	: m_rng(std::random_device{}())
{
	m_killConn = onKill.Connect([this](const KillEvent& ev)
	{
		++m_frameKills;
		if (ev.isCore)
			m_frameCoreKill = true;
		GET_SINGLE(SoundManager)->Play("break", 0.5f);
	});
}

Feedback::~Feedback()
{
	GET_SINGLE(Core)->SetShakeOffset({ 0.f, 0.f });
}

void Feedback::Update()
{
	if (m_frameKills > 0)
	{
		const float addShake = m_frameCoreKill ? 8.f : std::min(5.f, 0.9f + m_frameKills * 0.45f);
		m_shakePower = std::min(9.f, std::max(m_shakePower, addShake));

		if (m_frameCoreKill)
			Time::HitStop(0.14f);
		else if (m_frameKills >= 4)
			Time::HitStop(0.035f);

		m_frameKills = 0;
		m_frameCoreKill = false;
	}

	const float dt = Time::GetUnscaledDT();
	if (m_shakePower > 0.05f)
	{
		std::uniform_real_distribution<float> dist(-m_shakePower, m_shakePower);
		GET_SINGLE(Core)->SetShakeOffset({ dist(m_rng), dist(m_rng) });
		m_shakePower = std::max(0.f, m_shakePower - 28.f * dt);
	}
	else
	{
		m_shakePower = 0.f;
		GET_SINGLE(Core)->SetShakeOffset({ 0.f, 0.f });
	}
}
