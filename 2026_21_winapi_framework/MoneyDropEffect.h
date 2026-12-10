#pragma once
#include <random>
#include <vector>
#include "Object.h"
#include "Game/Common/ICamera.h"

class MoneyDropEffect :public Object
{
public:
    explicit MoneyDropEffect(const ICamera& camera, std::function<Vec2()> getPlayerPos);
    ~MoneyDropEffect() override;

    void Spawn(Vec2 worldPos, std::int64_t coin);
    void Update() override;
    void Render(HDC hdc) override;
private:
    struct Particle
    {
        Vec2 pos;
        Vec2 velocity;
        float remainingLife;
        float timer;
    };
    std::function<Vec2()> m_getPlayerPos;
    const ICamera& m_camera;
    std::vector<Particle> m_particles;
    std::mt19937 m_rng{ std::random_device{}() };
    HBRUSH m_moneyBrush = nullptr;
};

