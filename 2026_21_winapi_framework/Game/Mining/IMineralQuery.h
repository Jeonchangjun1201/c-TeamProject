#pragma once
#include <optional>
#include <vector>
#include "Vec2.h"
#include "Game/Common/GameTypes.h"

struct MineralSample
{
	MineralHandle handle{};
	Vec2 pos{};
	float radius = 0.f;
	MineralType type = MineralType::Stone;
	float hp = 0.f;
	float maxHp = 0.f;
};

struct PushOutResult
{
	Vec2 correction{};
	MineralHandle closestHit{};
	Vec2 hitPos{};
	bool collided = false;
};

class IMineralQuery
{
public:
	virtual ~IMineralQuery() = default;

	virtual void QueryCircle(
		Vec2 center,
		float radius,
		std::vector<MineralSample>& out,
		MineralHandle exclude = {}) const = 0;

	virtual void QueryRay(
		Vec2 origin,
		Vec2 dir,
		float maxDistance,
		float thickness,
		std::vector<MineralSample>& out) const = 0;

	virtual std::optional<MineralSample> Nearest(
		Vec2 pos,
		float maxRadius,
		MineralHandle exclude = {}) const = 0;

	virtual std::optional<MineralSample> Get(MineralHandle handle) const = 0;

	// Solid tunneling contact check: pushes a moving circle out of mineral walls and reports contact
	virtual PushOutResult ResolveBodyContact(Vec2 pos, float bodyRadius) const = 0;

	virtual std::optional<Vec2> GetCoreWorldPos() const = 0;
};
