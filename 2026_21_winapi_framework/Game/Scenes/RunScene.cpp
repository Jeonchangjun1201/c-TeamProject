#include "pch.h"
#include "Game/Scenes/RunScene.h"
#include "SceneManager.h"
#include "Game/Presentation/Backdrop.h"
#include "Game/World/MineralField.h"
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

	m_ctx->resolver = std::make_unique<HitResolver>(
		m_ctx->hitQueue,
		*m_field,
		*m_field,
		m_ctx->built.stats,
		m_ctx->built.features,
		std::vector<std::unique_ptr<IOnHitEffect>>{},
		std::vector<std::unique_ptr<IOnKillEffect>>{});

	auto* player = AddObject<Player>(
		Layer::Player,
		m_ctx->built.stats,
		m_ctx->built.features,
		m_ctx->hitQueue,
		*m_field,
		m_ctx->camera);

	AddObject<RunDriver>(Layer::Effect, *m_ctx->resolver, *player);

	m_ctx->connections.push_back(m_ctx->resolver->OnKill().Connect([this](const KillEvent& ev)
	{
		m_ctx->ledger.RecordKill(ev);
		if (m_field->GetAliveCount() == 0)
		{
			FinishRun();
		}
	}));
}

void RunScene::OnUpdate()
{
	if (!m_ctx || m_ctx->finished)
		return;

	m_ctx->ledger.Tick(fDT);

	if (GET_KEYDOWN(Key::ESC))
	{
		FinishRun();
	}
}

void RunScene::OnRelease()
{
	m_field = nullptr;
}

void RunScene::FinishRun()
{
	if (!m_ctx || m_ctx->finished)
		return;
	m_ctx->finished = true;

	m_session.CommitRun(m_ctx->ledger.ToReport(0.f));
	GET_SINGLE(SceneManager)->LoadScene(L"Result");
}
