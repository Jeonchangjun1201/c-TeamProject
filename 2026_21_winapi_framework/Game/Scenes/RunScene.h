#pragma once
#include <memory>
#include "Scene.h"
#include "Game/Domain/GameSession.h"
#include "Game/Scenes/RunContext.h"
#include "MoneyDropEffect.h"

class Player;
class MineralField;

class RunScene final : public Scene
{
public:
	explicit RunScene(GameSession& session);
	void Init() override;

protected:
	void OnBeforeRender(HDC hdc) override;
	void OnUpdate() override;
	void OnRelease() override;

public:
	Player* m_player = nullptr;
private:
	void FinishRun();

private:
	GameSession& m_session;
	std::unique_ptr<RunContext> m_ctx;
	MineralField* m_field = nullptr;

};
