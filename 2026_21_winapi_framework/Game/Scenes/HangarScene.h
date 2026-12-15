#pragma once
#include "Scene.h"
#include "Game/Domain/GameSession.h"

<<<<<<< Updated upstream
class UIButton;
=======
class CodexPanel;
>>>>>>> Stashed changes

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
	CodexPanel* m_codex = nullptr;
};
