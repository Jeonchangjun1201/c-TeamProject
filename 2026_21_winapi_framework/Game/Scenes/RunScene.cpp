#include "pch.h"
#include "Game/Scenes/RunScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/Presentation/Hud.h"
#include "Game/World/MineralField.h"
#include "Game/World/Player.h"
#include "Game/World/RunDriver.h"
#include "Game/Data/DepthTable.h"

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

	AddObject<Hud>(Layer::UI, m_ctx->fuel);

	AddObject<Backdrop>(Layer::BackGround, RGB(0, 0, 0), true, &m_ctx->camera);

	m_field = AddObject<MineralField>(
		Layer::Mineral,
		m_ctx->built.stats,
		m_ctx->camera);

	m_player = AddObject<Player>(
		Layer::Player,
		m_ctx->built.stats,
		m_ctx->built.features,
		m_ctx->hitQueue,
		*m_field,
		m_ctx->camera);

	auto* moneydropEffect = AddObject<MoneyDropEffect>(
		Layer::Effect,
		m_ctx->camera,
		[&] { return m_player->GetPos(); });
	auto* driver = AddObject<RunDriver>(Layer::Effect, *m_player, *m_field, m_ctx->hitQueue);
	driver->SetOnMineralBroken([=](const KillEvent& event)
	{
		moneydropEffect->Spawn(event.pos , event.reward);
		m_ctx->ledger.RecordKill(event);
		if (event.isCore)
			FinishRun();
	});
}

void RunScene::OnLateUpdate()
{
	if (m_ctx && m_player)
		m_ctx->camera.SnapTo(m_player->GetPos());
}

void RunScene::OnUpdate()
{
	if (!m_ctx || m_ctx->finished)
		return;

	m_ctx->fuel.Tick(fDT, 1.f);
	m_ctx->ledger.Tick(fDT);
	if (m_player)
		m_ctx->ledger.NoteDistance(m_player->GetPos().Length());

	if (GET_KEYDOWN(Key::ESC) || m_ctx->fuel.IsEmpty())
		FinishRun();
}

void RunScene::OnRelease()
{
	m_field = nullptr;
	m_player = nullptr;
}

void RunScene::FinishRun()
{
	if (!m_ctx || m_ctx->finished)
		return;
	m_ctx->finished = true;

	m_session.CommitRun(m_ctx->ledger.ToReport());
	GET_SINGLE(SceneManager)->LoadScene(L"Result");
}
