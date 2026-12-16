#pragma once
#include <array>
#include <functional>
#include <random>
#include "Object.h"
#include "Game/World/FollowCamera.h"
#include "Game/Mining/HitTypes.h"

class LootOrbSystem final : public Object
{
public:
	static constexpr size_t POOL_SIZE = 512;

	LootOrbSystem(
		const FollowCamera& camera,
		std::function<Vec2()> getCollectorPos);

	void SpawnFromKill(const KillEvent& ev);
	void Update() override;
	void Render(HDC hdc) override;

private:
	struct Orb
	{
		Vec2 pos{};
		Vec2 vel{};
		float age = 0.f;
		COLORREF color = 0;
		bool alive = false;
	};

	const FollowCamera& m_camera;
	std::function<Vec2()> m_getCollectorPos;
	std::array<Orb, POOL_SIZE> m_pool{};
	size_t m_cursor = 0;
	std::mt19937 m_rng;
};
