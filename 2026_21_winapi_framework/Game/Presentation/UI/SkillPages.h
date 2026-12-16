#pragma once
#include <span>
#include "Game/Data/UpgradeTable.h"

namespace SkillPages
{
	using Id = UpgradeId;
	struct Cell { Id id; int col, row; };
	// Each page shows one of the three independent routes to CoreSingularity.
	constexpr Cell drill[] = {
		{Id::OrbitBlades,0,0}, {Id::RicochetDrill,0,5},
		{Id::DrillPower,0,2}, {Id::HeavyBit,1,0}, {Id::BoreTempo,2,0}, {Id::ImpactLens,3,0},
		{Id::WideCut,1,1}, {Id::MoveSpeed,1,2}, {Id::Afterburner,2,2}, {Id::TankReserve,2,3},
		{Id::FireRate,1,4}, {Id::FuelTank,2,4}, {Id::LongHaul,3,4},
		{Id::LeanBurn,4,4}, {Id::Siphon,5,4}, {Id::PressureHull,4,3}, {Id::CoreSingularity,3,5}
	};
	constexpr Cell energy[] = {
		{Id::AreaBlast,0,2}, {Id::ChainLightning,1,2}, {Id::Capacitor,2,0},
		{Id::ArcRange,3,0}, {Id::Overload,4,0}, {Id::LaserBeam,2,2},
		{Id::BeamFocus,3,1}, {Id::CoreSingularity,3,2}, {Id::IonLens,3,3},
		{Id::SynAreaChain,2,4}, {Id::RiftMiner,3,4}, {Id::NovaWell,3,5},
		{Id::PulseCoil,1,4}, {Id::ResonanceAmp,0,0}, {Id::StormCell,1,0}
	};
	constexpr Cell drone[] = {
		{Id::DroneBay,0,2}, {Id::SwarmLink,1,0}, {Id::BayExpansion,2,0}, {Id::HaulDrone,2,1},
		{Id::DroneOverclock,1,2}, {Id::SynChainDrone,2,2}, {Id::CoreSingularity,3,2},
		{Id::Escort,2,3}, {Id::CritModule,1,4}, {Id::OreRefinery,2,4}, {Id::CrystalSieve,2,5}
	};
	constexpr std::span<const Cell> Page(int page)
	{
		if (page==0) return drill;
		if (page==1) return energy;
		return drone;
	}
	constexpr int X(Cell c) { return 39+c.col*66; }
	constexpr int Y(Cell c) { return 54+c.row*45; }
}
