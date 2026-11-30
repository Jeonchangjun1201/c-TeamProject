#pragma once
#include "Scene.h"
#include "Game/Domain/GameSession.h"

class UIButton;

class HangarScene final : public Scene
{
public:
	explicit HangarScene(GameSession& session);
	void Init() override;

protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

private:
	GameSession& m_session;
	UIButton* m_prevStageBtn = nullptr;
	UIButton* m_nextStageBtn = nullptr;
};
