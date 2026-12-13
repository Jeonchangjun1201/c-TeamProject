#include "pch.h"
#include "MoneyDropEffect.h"

MoneyDropEffect::MoneyDropEffect(const ICamera& camera, std::function<Vec2()> getPlayerPos)
    : m_camera(camera)
    , m_getPlayerPos(std::move(getPlayerPos))
    , m_moneyBrush(::CreateSolidBrush(RGB(255, 205, 70)))

{

}

MoneyDropEffect::~MoneyDropEffect()
{
    if (m_moneyBrush)
        ::DeleteObject(m_moneyBrush);
}

void MoneyDropEffect::Spawn(Vec2 worldPos , std::int64_t coin)
{ 
    std::uniform_real_distribution<float> angle(0.f, 2.f * PI);
    std::uniform_real_distribution<float> speed(70.f, 140.f);
    for(int i =0; i< coin; i++)
    {

        const Vec2 direction = Vec2::FromAngle(angle(m_rng));
        const Vec2 velocity = direction * speed(m_rng);

        m_particles.push_back({ worldPos, velocity, 0.f });
    }
}

void MoneyDropEffect::Update()
{
    const float dt = fDT;
    const Vec2 playerPos = m_getPlayerPos();

    constexpr float scatterDuration = 0.30f;
    constexpr float pullStart = 0.45f;
    constexpr float collectRadius = 8.f;

    for(auto& particle : m_particles )
    {
        const float scatterDt = std::clamp(
            scatterDuration - particle.timer, 0.f, dt);
        
        particle.pos += particle.velocity * scatterDt;
        particle.timer += dt;

        if (particle.timer < pullStart)
            continue;


        const Vec2 toPlayer = playerPos - particle.pos;
        const float distance = toPlayer.Length();

        if (distance > collectRadius)
        {
            const float pullTime = particle.timer - pullStart;
            const float pullSpeed = std::min(150.f + pullTime * 900.f, 600.f);

            const float step = std::min(pullSpeed * dt, distance); //distance는 남은 거리
            particle.pos += (toPlayer / distance) * step ;
        }
    }

    std::erase_if(m_particles, [=](const Particle& particle)
        {
            return particle.timer >= pullStart
                && (playerPos - particle.pos).Length()
                <= collectRadius;
        });
}

void MoneyDropEffect::Render(HDC hdc)
{
    for (auto& particle : m_particles)
    {
        Vec2 screen = m_camera.WorldToScreen(particle.pos);
        const int x = (screen.x);
        const int y = (screen.y);

        const RECT rect{ x - 2, y - 2, x + 3, y + 3 };
        ::FillRect(hdc, &rect, m_moneyBrush);
    }
}
