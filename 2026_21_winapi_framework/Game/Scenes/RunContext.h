#pragma once
#include <memory>
#include <vector>
#include "Game/Common/Signal.h"
#include "Game/Domain/StatBuilder.h"
#include "Game/Mining/HitQueue.h"
#include "Game/Mining/HitResolver.h"
#include "Game/Scenes/RunLedger.h"
#include "Game/World/ComboOverdrive.h"
#include "Game/World/FollowCamera.h"
#include "Game/World/FuelTank.h"

struct RunContext
{
	BuiltStats built;
	FollowCamera camera;
	ComboOverdrive overdrive;
	HitQueue hitQueue;
	FuelTank fuel;
	RunLedger ledger;
	std::unique_ptr<HitResolver> resolver;
	std::vector<ScopedConnection> connections;
	bool finished = false;

	RunContext(BuiltStats stats, int stage, bool stageHadCore, float viewW, float viewH)
		: built(std::move(stats))
		, camera(viewW, viewH)
		, fuel(built.stats.Get(StatId::FuelCapacity))
		, ledger(stage, stageHadCore)
	{
	}
};
