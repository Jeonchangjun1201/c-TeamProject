#pragma once
#include <random>
#include "Object.h"
#include "Game/Common/Signal.h"
#include "Game/Mining/HitTypes.h"

class Feedback final : public Object
{
public:
	explicit Feedback(Signal<const KillEvent&>& onKill);
	~Feedback() override;

	void Update() override;

private:
	int m_frameKills = 0;
	bool m_frameCoreKill = false;
	float m_shakePower = 0.f;
	std::mt19937 m_rng;
	ScopedConnection m_killConn;
};
