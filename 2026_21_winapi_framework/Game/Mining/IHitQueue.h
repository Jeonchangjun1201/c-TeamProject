#pragma once
#include "Game/Mining/HitTypes.h"

class IHitQueue
{
public:
	virtual ~IHitQueue() = default;
	virtual void Push(const HitRequest& request) = 0;
};
