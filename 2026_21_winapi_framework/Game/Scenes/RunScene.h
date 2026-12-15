#pragma once
#include <functional>
#include <memory>
#include "Scene.h"
#include "Game/Domain/GameSession.h"
#include "Game/Scenes/RunContext.h"

class MineralField;

class RunScene final : public Scene
{
public:
	explicit RunScene(GameSession& session);
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRelease() override;

private:
	void FinishRun();

private:
	GameSession& m_session;
	std::unique_ptr<RunContext> m_ctx;
	MineralField* m_field = nullptr;
	std::function<Vec2()> m_playerPos;
};
