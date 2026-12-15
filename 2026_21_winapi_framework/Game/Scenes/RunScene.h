#pragma once
#include <functional>
#include <memory>
#include <string>
#include "Scene.h"
#include "Game/Common/Signal.h"
#include "Game/Domain/GameSession.h"
#include "Game/Scenes/RunContext.h"

class MineralField;
class RunHud;
class Backdrop;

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

	GameSession& m_session;
	std::unique_ptr<RunContext> m_ctx;
	MineralField* m_field = nullptr;
<<<<<<< Updated upstream
	std::function<Vec2()> m_playerPos;
=======
	RunHud* m_hud = nullptr;
	Backdrop* m_backdrop = nullptr;
	ScopedConnection m_killConn;
	float m_gateDistance = 99999.f;
	std::wstring m_gateHint;
>>>>>>> Stashed changes
};
