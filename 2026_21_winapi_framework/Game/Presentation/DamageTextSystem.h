#pragma once
#include <array>
#include <string>
#include "Object.h"
#include "Game/Common/ICamera.h"
#include "Game/Common/Signal.h"
#include "Game/Mining/HitTypes.h"

class DamageTextSystem final : public Object
{
public:
	static constexpr size_t POOL_SIZE = 192;

	DamageTextSystem(Signal<const DamageEvent&>& onDamage, const ICamera& camera);

	void Update() override;
	void Render(HDC hdc) override;

private:
	struct Entry
	{
		Vec2 pos{};
		float life = 0.f;
		std::wstring text;
		COLORREF color = RGB(255, 255, 255);
		bool alive = false;
	};

	void Spawn(const DamageEvent& ev);

private:
	const ICamera& m_camera;
	std::array<Entry, POOL_SIZE> m_pool{};
	size_t m_cursor = 0;
	ScopedConnection m_dmgConn;
};
