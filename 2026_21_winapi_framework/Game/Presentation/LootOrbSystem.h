#pragma once
#include <array>
#include <functional>
#include <random>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Common/Signal.h"
#include "Game/Mining/HitTypes.h"

class LootOrbSystem final : public Object
{
public:
	static constexpr size_t POOL_SIZE = 512;

	LootOrbSystem(
		Signal<const KillEvent&>& onKill,
		const ICamera& camera,
		std::function<Vec2()> getCollectorPos);
	~LootOrbSystem() override;

	void Update() override;
	void Render(HDC hdc) override;

private:
	struct Orb
	{
		Vec2 pos{};
		Vec2 vel{};
		float age = 0.f;
		uint8_t currencyIdx = 0;
		bool alive = false;
	};

	void SpawnFromKill(const KillEvent& ev);

private:
	const ICamera& m_camera;
	std::function<Vec2()> m_getCollectorPos;
	std::array<Orb, POOL_SIZE> m_pool{};
	size_t m_cursor = 0;
	std::mt19937 m_rng;
	ScopedConnection m_killConn;

	std::array<HBRUSH, ToIndex(Currency::Count)> m_brushes{};
};
