#include "pch.h"
#include "Game/Scenes/RunScene.h"
#include "Core.h"
#include "SceneManager.h"
#include "Game/Data/DepthTable.h"
#include "Game/Data/MineralTable.h"
#include "Game/Data/RarityTable.h"
#include "Game/Mining/EffectFactory.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/DamageTextSystem.h"
#include "Game/Presentation/Feedback.h"
#include "Game/Presentation/Hud.h"
#include "Game/Presentation/LootOrbSystem.h"
#include "Game/Presentation/ParticleSystem.h"
#include "Game/World/BoomerangWeapon.h"
#include "Game/World/Drone.h"
#include "Game/World/DroneSwarm.h"
#include "Game/World/FlameField.h"
#include "Game/World/MineLayer.h"
#include "Game/World/MineralField.h"
#include "Game/World/OrbitGuardian.h"
#include "Game/World/OreRocket.h"
#include "Game/World/Player.h"
#include "Game/World/RunDriver.h"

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

	m_field = AddObject<MineralField>(
		Layer::Mineral,
		m_ctx->built.stats,
		m_ctx->camera);

	EffectBundle effects = EffectFactory::Create(m_ctx->built.features);
	m_ctx->resolver = std::make_unique<HitResolver>(
		m_ctx->hitQueue,
		*m_field,
		*m_field,
		m_ctx->built.stats,
		m_ctx->built.features,
		std::move(effects.onHit),
		std::move(effects.onKill));

	auto* player = AddObject<Player>(
		Layer::Player,
		m_ctx->built.stats,
		m_ctx->built.features,
		m_ctx->hitQueue,
		*m_field,
		m_ctx->camera,
		//m_ctx->overdrive,
		m_ctx->resolver->OnKill());

	auto getPlayerPos = [player]() { return player->GetPos(); };
	auto getPlayerAim = [player]() { return player->GetAimDir(); };
	auto getDashRatio = [player]() { return player->GetDashReadyRatio(); };

	DroneSwarm::SpawnForRun(m_ctx->built.stats, player->GetPos(),
		[this, getPlayerPos](Vec2 spawnPos) -> Drone*
		{
			auto* drone = AddObject<Drone>(
				Layer::Drone,
				m_ctx->built.stats,
				m_ctx->hitQueue,
				*m_field,
				m_ctx->camera,
				getPlayerPos);
			drone->SetPos(spawnPos);
			return drone;
		});

	if (m_ctx->built.features.Has(FeatureId::OrbitGuardian))
	{
		AddObject<OrbitGuardian>(
			Layer::Drone,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			getPlayerPos);
	}
	if (m_ctx->built.features.Has(FeatureId::FlameField))
	{
		AddObject<FlameField>(
			Layer::Effect,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			getPlayerPos);
	}
	if (m_ctx->built.features.Has(FeatureId::Boomerang))
	{
		AddObject<BoomerangWeapon>(
			Layer::Drone,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			getPlayerPos,
			getPlayerAim);
	}
	if (m_ctx->built.features.Has(FeatureId::OreRocket))
	{
		AddObject<OreRocket>(
			Layer::Drone,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			getPlayerPos);
	}
	if (m_ctx->built.features.Has(FeatureId::MineField))
	{
		AddObject<MineLayer>(
			Layer::Effect,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			getPlayerPos);
	}

	// RunDriver on Effect layer processes hits, overdrive, fuel, and follow camera each FixedUpdate
	AddObject<RunDriver>(
		Layer::Effect,
		*m_ctx->resolver,
		m_ctx->fuel,
		m_ctx->overdrive,
		m_ctx->camera,
		m_ctx->built.stats,
		getPlayerPos,
		getPlayerAim,
		256);

	m_playerPos = getPlayerPos;

	AddObject<LootOrbSystem>(Layer::Effect, m_ctx->resolver->OnKill(), m_ctx->camera, getPlayerPos);
	AddObject<ParticleSystem>(Layer::Effect, m_ctx->resolver->OnKill(), m_ctx->camera);
	AddObject<DamageTextSystem>(Layer::Effect, m_ctx->resolver->OnDamage(), m_ctx->camera);
	AddObject<Feedback>(Layer::Effect, m_ctx->resolver->OnKill());
	AddObject<Hud>(
		Layer::UI,
		m_ctx->fuel,
		m_ctx->ledger,
		m_ctx->overdrive,
		m_ctx->camera,
		*m_field,
		m_ctx->built.features,
		getPlayerPos,
		getDashRatio);

	m_ctx->connections.push_back(m_ctx->resolver->OnKill().Connect([this](const KillEvent& ev)
	{
		//m_ctx->overdrive.OnKill(ev.depth);
		m_ctx->ledger.RecordKill(ev, m_ctx->overdrive.GetRewardMultiplier());
		if (!ev.isCore)
		{
			const float gain = m_ctx->built.stats.Get(StatId::FuelRefill)
				* GetRarityDef(GetMineralDef(ev.type).rarity).fuelRefillMult;
			m_ctx->fuel.Refill(gain);
		}
		if (ev.isCore)
		{
			FinishRun();
		}
	}));

	m_ctx->connections.push_back(m_ctx->fuel.OnEmpty().Connect([this]()
	{
		FinishRun();
	}));
}

void RunScene::OnUpdate()
{
	if (!m_ctx || m_ctx->finished)
		return;

	m_ctx->ledger.Tick(fDT);
	if (m_playerPos)
		m_ctx->ledger.NoteDistance(m_playerPos().Length());

	if (GET_KEYDOWN(Key::ESC))
	{
		FinishRun();
	}
}

void RunScene::OnRelease()
{
	m_field = nullptr;
	GET_SINGLE(Core)->SetShakeOffset({ 0.f, 0.f });
}

void RunScene::FinishRun()
{
	if (!m_ctx || m_ctx->finished)
		return;
	m_ctx->finished = true;

	const float coreHpAfter = m_field ? m_field->GetCoreHpRemaining() : 0.f;
	m_session.CommitRun(m_ctx->ledger.ToReport(coreHpAfter));
	GET_SINGLE(SceneManager)->LoadScene(L"Result");
}
