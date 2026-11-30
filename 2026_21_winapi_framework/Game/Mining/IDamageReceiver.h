#pragma once
#include <optional>
#include "Game/Mining/HitTypes.h"

struct HitResult
{
	bool applied = false;
	Vec2 hitPos{};
	float appliedDamage = 0.f;
	std::optional<KillEvent> kill;
};

class IDamageReceiver
{
public:
	virtual ~IDamageReceiver() = default;
	virtual HitResult ApplyHit(const HitRequest& request) = 0;
};
