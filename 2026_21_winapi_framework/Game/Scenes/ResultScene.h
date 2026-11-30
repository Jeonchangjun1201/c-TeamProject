#pragma once
#include "Scene.h"
#include "Game/Domain/GameSession.h"

class ResultScene final : public Scene
{
public:
	explicit ResultScene(GameSession& session);
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

private:
	GameSession& m_session;
};
