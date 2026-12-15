#pragma once
#include "Game/Domain/StatBuilder.h"
#include "Game/Mining/HitQueue.h"
#include "Game/Scenes/RunLedger.h"
#include "Game/World/FollowCamera.h"
#include "Game/World/FuelTank.h"
struct RunContext
{
	BuiltStats built;
	FollowCamera camera;
	HitQueue hitQueue;
	RunLedger ledger;
	FuelTank fuel;
	bool finished = false;

	RunContext(BuiltStats stats, float viewW, float viewH)
		: built(std::move(stats))
		, fuel(built.stats.Get(StatId::FuelCapacity))
		, camera(viewW, viewH)
	{
	}
};
