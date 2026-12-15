#include <cassert>
#include "Game/Domain/CoreCollection.h"
#include "Game/Domain/GameSession.h"

static void TestWeaponTree()
{
	GameSession game;
	auto count = [&](StatId id) { return game.BuildCurrentStats().stats.Get(id); };
	assert(count(StatId::OrbitBladeCount) == 0);
	assert(count(StatId::RicochetCount) == 0);
	assert(!game.BuyUpgrade(UpgradeId::OrbitBlades));
	game.GetWallet().Add(Currency::Ore, 5000);
	assert(game.BuyUpgrade(UpgradeId::AreaBlast));
	assert(game.BuyUpgrade(UpgradeId::ChainLightning));
	assert(game.BuildCurrentStats().features.Has(FeatureId::ChainLightning));
	assert(count(StatId::RicochetCount) == 0);
	assert(game.BuyUpgrade(UpgradeId::DrillPower));
	assert(game.BuyUpgrade(UpgradeId::FireRate));
	assert(count(StatId::OrbitBladeCount) == 0);
	assert(count(StatId::RicochetCount) == 0);
	for (int i = 1; i <= 5; ++i)
	{
		assert(game.BuyUpgrade(UpgradeId::OrbitBlades));
		assert(count(StatId::OrbitBladeCount) == i);
		assert(count(StatId::RicochetCount) == i - 1);
		assert(game.BuyUpgrade(UpgradeId::RicochetDrill));
		assert(count(StatId::RicochetCount) == i);
	}
	assert(!game.BuyUpgrade(UpgradeId::OrbitBlades));
	assert(!game.BuyUpgrade(UpgradeId::RicochetDrill));
}

int main()
{
	TestWeaponTree();
	GameSession session;
	CoreCollection book;
	assert(!book.Record(0));
	assert(!book.Record(3));
	assert(!book.Record(1u << 24));
	const auto first = book.Bit(0, 0);
	assert(book.Record(first));
	assert(!book.Record(first));
	RunReport run{};
	run.newCores = book.found;
	run.earned[0] = 100;
	session.CommitRun(run);
	assert(!session.GetLastReport().completedCollection);
	assert(session.GetWallet().Get(Currency::Ore) == 100);
	CoreCollection next;
	next.known = session.GetProgression().coreMask;
	assert(!next.Record(first));
	for (size_t tier = 0; tier < RARITY_COUNT; ++tier)
		for (size_t family = 0; family < CoreCollection::Names.size(); ++family)
			next.Record(next.Bit(tier, family));
	assert(std::popcount(next.found) == 23);
	run.newCores = next.found;
	session.CommitRun(run);
	assert(session.GetLastReport().completedCollection);
	assert(session.GetProgression().coreMask == CoreCollection::All);
	session.CommitRun(run);
	assert(!session.GetLastReport().completedCollection);
	GameSession restarted;
	assert(restarted.GetProgression().coreMask == 0);
	assert(restarted.GetWallet().Get(Currency::Ore) == 0);
}
