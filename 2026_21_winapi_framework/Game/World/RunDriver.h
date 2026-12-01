#pragma once
#include "Object.h"
#include "Game/Mining/HitResolver.h"

class RunDriver final : public Object
{
public:
	RunDriver(HitResolver& resolver, Object& player);

	void FixedUpdate(float dt) override;

private:
	HitResolver& m_resolver;
	Object& m_player;
};
