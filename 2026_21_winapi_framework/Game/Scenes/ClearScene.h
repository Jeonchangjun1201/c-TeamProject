#pragma once
#include "Scene.h"
#include "Game/Domain/GameSession.h"

class ClearScene final : public Scene
{
public:
	explicit ClearScene(GameSession& session, bool codex = false);
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

private:
	GameSession& m_session;
	bool m_codex;
};
