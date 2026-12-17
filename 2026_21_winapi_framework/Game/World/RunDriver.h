#pragma once
#include <functional>
#include "Object.h"

class DamageTextSystem;
class HitQueue;
class HitResolver;
struct KillEvent;

class RunDriver final : public Object
{
public:
	RunDriver(HitQueue& queue, HitResolver& resolver, DamageTextSystem& damageText, const bool& finished);
	void SetOnMineralBroken(std::function<void(const KillEvent&)> callback);
	void FixedUpdate(float dt) override;

private:
	HitQueue& m_queue;
	HitResolver& m_resolver;
	DamageTextSystem& m_damageText;
	const bool& m_finished;
	std::function<void(const KillEvent&)> m_onMineralBroken;
};
