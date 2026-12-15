#include "pch.h"
#include "Game/Scenes/RunScene.h"
#include "Core.h"
#include "SceneManager.h"
#include "Game/Data/DepthTable.h"
<<<<<<< Updated upstream
#include "Game/Data/MineralTable.h"
#include "Game/Data/RarityTable.h"
#include "Game/Mining/EffectFactory.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/DamageTextSystem.h"
#include "Game/Presentation/Feedback.h"
#include "Game/Presentation/Hud.h"
#include "Game/Presentation/LootOrbSystem.h"
#include "Game/Presentation/ParticleSystem.h"
=======
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/DamageTextSystem.h"
#include "Game/Presentation/Feedback.h"
#include "Game/Presentation/ParticleSystem.h"
#include "Game/Presentation/RunHud.h"
#include "Game/Mining/EffectFactory.h"
#include "Game/Mining/HitResolver.h"
>>>>>>> Stashed changes
#include "Game/World/Drone.h"
#include "Game/World/DroneSwarm.h"
#include "Game/World/MineralField.h"
#include "Game/World/OrbitBlades.h"
#include "Game/World/Player.h"
#include "Game/World/RunDriver.h"
#include "Game/World/SerpentDrill.h"

namespace
{
	std::wstring MakeBuildSummary(const BuiltStats& built)
	{
		const auto& s = built.stats;
		std::wstring text = std::format(
			L"빌드  피해 {:.0f}  속도 {:.1f}  사거리 {:.0f}",
			s.Get(StatId::Damage), s.Get(StatId::FireRate), s.Get(StatId::Range));
		if (built.features.Has(FeatureId::LaserBeam))
			text += L"  [레이저]";
		if (built.features.Has(FeatureId::ChainLightning))
			text += L"  [연쇄]";
		if (built.features.Has(FeatureId::OrbitBlades))
			text += L"  [궤도]";
		if (built.features.Has(FeatureId::SerpentDrill))
			text += L"  [뱀]";
		if (built.features.Has(FeatureId::AreaBlast))
			text += L"  [장판]";
		const int drones = static_cast<int>(s.Get(StatId::DroneCount));
		if (drones > 0)
			text += std::format(L"  [드론 x{}]", drones);
		return text;
	}
}

RunScene::RunScene(GameSession& session)
	: m_session(session)
{
}

void RunScene::Init()
{
	m_session.SyncUnlockGates();

	m_ctx = std::make_unique<RunContext>(
		m_session.BuildCurrentStats(),
		static_cast<float>(WINDOW_WIDTH),
		static_cast<float>(WINDOW_HEIGHT));

	m_ctx->camera.SnapTo({ 0.f, 0.f });

<<<<<<< Updated upstream
	AddObject<Backdrop>(Layer::BackGround, RGB(14, 17, 26), true, &m_ctx->camera);
=======
	auto getLevel = [this](UpgradeId id) { return m_session.GetUpgrades().GetLevel(id); };
	m_gateDistance = GetDepthGateDistance(getLevel);
	const DepthBand* locked = GetLockedDepthBand(getLevel);
	if (locked)
	{
		m_gateHint = std::format(L"[{}] 해금 시 {} 진입 가능",
			GetUpgradeDef(locked->requiredUpgrade).name, locked->zoneName);
	}
	else
	{
		m_gateHint.clear();
	}

	m_backdrop = AddObject<Backdrop>(Layer::BackGround, RGB(14, 17, 26), true, &m_ctx->camera, m_gateDistance);
>>>>>>> Stashed changes

	m_field = AddObject<MineralField>(
		Layer::Mineral,
		m_ctx->built.stats,
		m_ctx->camera);
	m_field->SetOnMineralSeen([this](MineralType type, float radius)
	{
		m_session.GetProgression().NoteSeen(type, radius);
	});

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
<<<<<<< Updated upstream
		m_ctx->camera,
		//m_ctx->overdrive,
		m_ctx->resolver->OnKill());
=======
		m_ctx->camera);
	m_player->SetDepthGate(m_gateDistance - 2.f,
		m_gateHint.empty() ? nullptr : m_gateHint.c_str());

	auto effects = EffectFactory::Create(m_ctx->built.features);
	m_ctx->resolver = std::make_unique<HitResolver>(
		m_ctx->hitQueue,
		*m_field,
		*m_field,
		m_ctx->built.stats,
		m_ctx->built.features,
		std::move(effects.onHit),
		std::move(effects.onKill));

	AddObject<ParticleSystem>(Layer::Effect, m_ctx->resolver->OnKill(), m_ctx->camera);
	AddObject<DamageTextSystem>(Layer::Effect, m_ctx->resolver->OnDamage(), m_ctx->camera);
	AddObject<Feedback>(Layer::Effect, m_ctx->resolver->OnKill());

	auto* moneydropEffect = AddObject<MoneyDropEffect>(
		Layer::Effect,
		m_ctx->camera,
		[this] { return m_player->GetPos(); });

	m_killConn = m_ctx->resolver->OnKill().Connect([this, moneydropEffect](const KillEvent& event)
	{
		moneydropEffect->Spawn(event.pos, event.reward);
		m_ctx->ledger.RecordKill(event);

		m_session.GetProgression().NoteKill(event.type, event.radius);
		m_session.SyncUnlockGates();

		if (event.isCore)
			FinishRun();
	});

	AddObject<RunDriver>(Layer::Effect, *m_ctx->resolver);

	const std::wstring summary = MakeBuildSummary(m_ctx->built);
	m_hud = AddObject<RunHud>(
		Layer::UI,
		m_ctx->ledger,
		m_ctx->camera,
		*m_field,
		[this] { return m_player->GetPos(); },
		summary.c_str());

	DroneSwarm::SpawnForRun(m_ctx->built.stats, { 0.f, 0.f },
		[this](Vec2 pos) -> Drone*
		{
			auto* drone = AddObject<Drone>(
				Layer::Drone,
				m_ctx->built.stats,
				m_ctx->hitQueue,
				*m_field,
				m_ctx->camera,
				[this] { return m_player->GetPos(); });
			drone->SetPos(pos);
			return drone;
		});

	if (m_ctx->built.features.Has(FeatureId::OrbitBlades))
	{
		AddObject<OrbitBlades>(
			Layer::Drone,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			[this] { return m_player->GetPos(); });
	}

	if (m_ctx->built.features.Has(FeatureId::SerpentDrill))
	{
		AddObject<SerpentDrill>(
			Layer::Drone,
			m_ctx->built.stats,
			m_ctx->hitQueue,
			*m_field,
			m_ctx->camera,
			[this] { return m_player->GetPos(); });
	}
}
>>>>>>> Stashed changes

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
<<<<<<< Updated upstream
	if (m_playerPos)
		m_ctx->ledger.NoteDistance(m_playerPos().Length());
=======
	if (m_player)
	{
		m_ctx->ledger.NoteDistance(m_player->GetPos().Length());
		if (m_hud)
			m_hud->SetGateMessage(m_player->GetGateMessage());
	}
>>>>>>> Stashed changes

	if (GET_KEYDOWN(Key::ESC))
	{
		FinishRun();
	}
}

void RunScene::OnRelease()
{
	m_field = nullptr;
<<<<<<< Updated upstream
	GET_SINGLE(Core)->SetShakeOffset({ 0.f, 0.f });
=======
	m_player = nullptr;
	m_hud = nullptr;
	m_backdrop = nullptr;
	if (m_ctx)
		m_ctx->resolver.reset();
>>>>>>> Stashed changes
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
