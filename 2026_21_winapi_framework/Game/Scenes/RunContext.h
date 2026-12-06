#pragma once
#include "Game/Domain/StatBuilder.h"
#include "Game/Mining/HitQueue.h"
#include "Game/Scenes/RunLedger.h"
#include "Game/World/FollowCamera.h"

struct RunContext
{
	BuiltStats built;
	FollowCamera camera;
	HitQueue hitQueue;
	RunLedger ledger;
	bool finished = false;

	RunContext(BuiltStats stats, float viewW, float viewH)
		: built(std::move(stats))
		, camera(viewW, viewH)
	{
	}
};
