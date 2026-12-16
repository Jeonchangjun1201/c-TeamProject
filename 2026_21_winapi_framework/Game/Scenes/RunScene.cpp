#include "pch.h"
#include "Game/Scenes/RunScene.h"
#include "Core.h"
#include "SceneManager.h"
#include "Game/Data/DepthTable.h"
#include "Game/Data/MineralTable.h"
#include "Game/Data/RarityTable.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/DamageTextSystem.h"
#include "Game/Presentation/Feedback.h"
#include "Game/Presentation/Hud.h"
#include "Game/Presentation/LootOrbSystem.h"
#include "Game/Presentation/ParticleSystem.h"
#include "Game/World/Drone.h"
#include "Game/World/DroneSwarm.h"
#include "Game/World/MineralField.h"
#include "Game/World/Player.h"
#include "Game/World/OrbitBlades.h"
#include "Game/World/AutoVolley.h"

RunScene::RunScene(GameSession& session)
	: m_session(session)
{
}

void RunScene::Init()
{
	m_ctx = std::make_unique<RunContext>(
		m_session.BuildCurrentStats(),
		static_cast<float>(WINDOW_WIDTH),
		static_cast<float>(WINDOW_HEIGHT));

	m_ctx->camera.SnapTo({ 0.f, 0.f });

	AddObject<Backdrop>(Layer::BackGround, RGB(14, 17, 26), true, &m_ctx->camera);

	auto* field = AddObject<MineralField>(
		Layer::Mineral,
		m_ctx->built.stats,
		m_ctx->camera, m_session.GetProgression().coreMask);

	m_ctx->resolver = std::make_unique<HitResolver>(
		m_ctx->hitQueue, *field, m_ctx->built.stats, m_ctx->built.features);

	m_player = AddObject<Player>(
		Layer::Player,
		m_ctx->built.stats,
		m_ctx->built.features,
		m_ctx->hitQueue,
		*field,
		m_ctx->camera);

	auto getPlayerPos = [this]() { return m_player->GetPos(); };

	auto& cores = m_ctx->ledger.cores;
	m_ctx->ledger.visitedZones = m_session.GetProgression().visitedZones;
	m_ctx->ledger.Visit(0.f);
	cores.known = m_session.GetProgression().coreMask;
	const auto& stats = m_ctx->built.stats;
	if (stats.Get(StatId::OrbitBladeCount) > 0.f)
		AddObject<OrbitBlades>(Layer::Drone, stats, m_ctx->hitQueue,
			*field, m_ctx->camera, getPlayerPos);

	if (stats.Get(StatId::RicochetCount) > 0.f || m_ctx->built.features.Has(FeatureId::ChainLightning))
		AddObject<AutoVolley>(Layer::Drone, stats, m_ctx->built.features,
			m_ctx->hitQueue, *field, m_ctx->camera, getPlayerPos);

	DroneSwarm::SpawnForRun(m_ctx->built.stats, m_player->GetPos(),
		[this, field, getPlayerPos](Vec2 spawnPos) -> Drone*
		{
			auto* drone = AddObject<Drone>(
				Layer::Drone,
				m_ctx->built.stats,
				m_ctx->hitQueue,
				*field,
				m_ctx->camera,
				getPlayerPos);
			drone->SetPos(spawnPos);
			return drone;
		});

	m_coins = AddObject<LootOrbSystem>(Layer::Effect, m_ctx->camera, getPlayerPos);
	m_particles = AddObject<ParticleSystem>(Layer::Effect, m_ctx->camera);
	m_damageText = AddObject<DamageTextSystem>(Layer::Effect, m_ctx->camera);
	m_feedback = AddObject<Feedback>(Layer::Effect);
	AddObject<Hud>(
		Layer::UI,
		m_ctx->fuel,
		m_ctx->ledger,
		getPlayerPos);
}

void RunScene::OnFixedUpdate(float dt)
{
	if (!m_ctx || m_ctx->finished)
		return;

	// Limit chain reactions to the same budget per physics step.
	constexpr int maxHits = 256;
	HitRequest request{};
	for (int i = 0; i < maxHits && m_ctx->hitQueue.TryPop(request); ++i)
	{
		const HitResult result = m_ctx->resolver->Resolve(request);
		if (!result.applied)
			continue;
		m_damageText->Spawn({ result.hitPos, result.appliedDamage, request.source,
			request.isCrit });
		if (result.kill)
		{
			OnMineralBroken(*result.kill);
			if (m_ctx->finished)
				return;
		}
	}

	const auto& stats = m_ctx->built.stats;
	const float drain = FuelDrainPerSecond(m_player->GetPos().Length(),
		stats.Get(StatId::FuelEfficiency), stats.Get(StatId::PressureShield));
	m_ctx->fuel.Tick(dt, drain);
	if (m_ctx->fuel.IsEmpty())
		FinishRun();
}

void RunScene::OnMineralBroken(const KillEvent& ev)
{
	m_coins->SpawnFromKill(ev);
	m_particles->SpawnBurst(ev);
	m_feedback->OnMineralBroken(ev);
	m_ctx->ledger.RecordKill(ev);

	if (!ev.isCore)
	{
		const auto rarity = GetMineralDef(ev.type).rarity;
		m_ctx->fuel.Refill(m_ctx->built.stats.Get(StatId::FuelRefill)
			* GetRarityDef(rarity).fuelRefillMult);
	}

	const auto& cores = m_ctx->ledger.cores;
	if ((cores.known | cores.found) == CoreCollection::All && cores.found)
		FinishRun();
}

void RunScene::OnUpdate()
{
	if (!m_ctx || m_ctx->finished)
		return;

	m_ctx->ledger.Tick(fDT);
	const float distance = m_player->GetPos().Length();
	m_ctx->ledger.NoteDistance(distance);
	m_ctx->ledger.Visit(distance);

	if (GET_KEYDOWN(Key::ESC))
	{
		FinishRun();
	}
}

void RunScene::OnLateUpdate()
{
	if (m_ctx && m_player)
		m_ctx->camera.SnapTo(m_player->GetPos());
}

void RunScene::OnRelease()
{
	m_player = nullptr;
	m_coins = nullptr;
	m_particles = nullptr;
	m_damageText = nullptr;
	m_feedback = nullptr;
	GET_SINGLE(Core)->SetShakeOffset({ 0.f, 0.f });
}

void RunScene::FinishRun()
{
	if (!m_ctx || m_ctx->finished)
		return;
	m_ctx->finished = true;

	m_session.CommitRun(m_ctx->ledger.ToReport());
	GET_SINGLE(SceneManager)->LoadScene(L"Result");
}
