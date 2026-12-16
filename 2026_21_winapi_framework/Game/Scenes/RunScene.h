#pragma once
#include <memory>
#include "Scene.h"
#include "Game/Domain/GameSession.h"
#include "Game/Scenes/RunContext.h"

class Player;
class LootOrbSystem;
class ParticleSystem;
class DamageTextSystem;
class Feedback;

class RunScene final : public Scene
{
public:
	explicit RunScene(GameSession& session);
	void Init() override;

protected:
	void OnUpdate() override;
	void OnFixedUpdate(float dt) override;
	void OnLateUpdate() override;
	void OnRelease() override;

private:
	void OnMineralBroken(const KillEvent& ev);
	void FinishRun();

private:
	GameSession& m_session;
	std::unique_ptr<RunContext> m_ctx;
	Player* m_player = nullptr;
	LootOrbSystem* m_coins = nullptr;
	ParticleSystem* m_particles = nullptr;
	DamageTextSystem* m_damageText = nullptr;
	Feedback* m_feedback = nullptr;
};
