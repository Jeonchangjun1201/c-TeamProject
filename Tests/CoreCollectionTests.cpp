#include <cassert>
#include <cmath>
#include "Game/Presentation/UI/SkillPages.h"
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

static void TestCollectionRewards()
{
	GameSession game;
	auto before = game.BuildCurrentStats();
	RunReport report{};
	report.maxDistance = 100;
	report.visitedZones = 3;
	report.newCores = CoreCollection::All;
	game.CommitRun(report);
	assert(game.GetLastReport().newRecord);
	report.visitedZones = 4;
	game.CommitRun(report);
	assert(!game.GetLastReport().newRecord);
	assert(game.GetProgression().visitedZones == 7);
	auto after = game.BuildCurrentStats();
	auto check = [&](StatId id, float factor, float flat = 0.f) {
		assert(std::abs(after.stats.Get(id) - before.stats.Get(id) * factor - flat) < .001f);
	};
	check(StatId::Damage, 1.05f);
	check(StatId::FireRate, 1.1f);
	check(StatId::Range, 1.f, 12.f);
	check(StatId::RewardMultiplier, 1.1f);
}

static void TestSkillPages()
{
	std::array<int, UPGRADE_COUNT> seen{};
	for (int page = 0; page < 3; ++page)
	{
		bool occupied[6][6]{};
		for (auto cell : SkillPages::Page(page))
		{
			assert(cell.col >= 0 && cell.col < 6 && cell.row >= 0 && cell.row < 6);
			assert(!occupied[cell.col][cell.row]);
			occupied[cell.col][cell.row] = true;
			++seen[static_cast<size_t>(cell.id)];
		}
	}
	for (size_t i = 0; i < seen.size(); ++i)
		assert(seen[i] == (i == static_cast<size_t>(UpgradeId::CoreSingularity) ? 3 : 1));
}

int main()
{
	TestCollectionRewards();
	TestSkillPages();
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
