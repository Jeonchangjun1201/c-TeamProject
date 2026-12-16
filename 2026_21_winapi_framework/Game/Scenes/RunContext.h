#pragma once
#include <memory>
#include "Game/Domain/StatBuilder.h"
#include "Game/Mining/HitQueue.h"
#include "Game/Mining/HitResolver.h"
#include "Game/Scenes/RunLedger.h"
#include "Game/World/FollowCamera.h"
#include "Game/World/FuelTank.h"

struct RunContext
{
	BuiltStats built;
	FollowCamera camera;
	HitQueue hitQueue;
	FuelTank fuel;
	RunLedger ledger;
	std::unique_ptr<HitResolver> resolver;
	bool finished = false;

	RunContext(BuiltStats stats, float viewW, float viewH)
		: built(std::move(stats))
		, camera(viewW, viewH)
		, fuel(built.stats.Get(StatId::FuelCapacity))
	{
	}
};
