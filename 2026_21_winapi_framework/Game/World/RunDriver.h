#pragma once
#include <functional>
#include "Object.h"

class HitQueue;
class MineralField;
struct KillEvent;

class RunDriver final : public Object
{
public:
	RunDriver(Object& player, MineralField& field, HitQueue& hitQueue);

	void SetOnMineralBroken(std::function<void(const KillEvent&)> callback);
	void FixedUpdate(float dt) override;

private:
	Object& m_player;
	MineralField& m_field;
	HitQueue& m_hitQueue;
	std::function<void(const KillEvent&)> m_onMineralBroken;
};
