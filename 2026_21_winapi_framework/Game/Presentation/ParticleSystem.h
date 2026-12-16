#pragma once
#include <array>
#include <random>
#include "Object.h"
#include "Game/World/FollowCamera.h"
#include "Game/Mining/HitTypes.h"

class ParticleSystem final : public Object
{
public:
	static constexpr size_t POOL_SIZE = 2000;

	ParticleSystem(const FollowCamera& camera);
	~ParticleSystem() override;

	void SpawnBurst(const KillEvent& ev);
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

	const FollowCamera& m_camera;
	std::array<Particle, POOL_SIZE> m_pool{};
	size_t m_cursor = 0;
	std::mt19937 m_rng;

	std::array<HBRUSH, ToIndex(MineralType::Count)> m_brushes{};
};
