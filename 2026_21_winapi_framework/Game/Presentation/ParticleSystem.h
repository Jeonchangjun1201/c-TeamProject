#pragma once
#include <array>
#include <random>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Common/Signal.h"
#include "Game/Mining/HitTypes.h"

class ParticleSystem final : public Object
{
public:
	static constexpr size_t POOL_SIZE = 2000;

	ParticleSystem(Signal<const KillEvent&>& onKill, const ICamera& camera);
	~ParticleSystem() override;

	void Update() override;
	void Render(HDC hdc) override;

private:
	struct Particle
	{
		Vec2 pos{};
		Vec2 vel{};
		float life = 0.f;
		float maxLife = 0.f;
		float size = 2.f;
		uint8_t typeIndex = 0;
		bool alive = false;
	};

	void SpawnBurst(const KillEvent& ev);

private:
	const ICamera& m_camera;
	std::array<Particle, POOL_SIZE> m_pool{};
	size_t m_cursor = 0;
	std::mt19937 m_rng;
	ScopedConnection m_killConn;

	std::array<HBRUSH, ToIndex(MineralType::Count)> m_brushes{};
};
