#pragma once
#include <algorithm>

class ComboOverdrive
{
public:
	static constexpr float COMBO_TIMEOUT = 3.2f;
	static constexpr float OVERDRIVE_DURATION = 4.5f;

	void OnKill(int chainDepth)
	{
		++m_combo;
		m_comboTimer = COMBO_TIMEOUT;

		if (!m_overdrive)
		{
			const float gain = 0.065f + static_cast<float>(chainDepth) * 0.025f;
			m_heat = std::min(1.f, m_heat + gain);
			if (m_heat >= 1.f)
			{
				m_overdrive = true;
				m_overdriveTimer = OVERDRIVE_DURATION;
			}
		}
		else
		{
			// Extending overdrive slightly on chain kills rewards aggressive tunneling
			m_overdriveTimer = std::min(OVERDRIVE_DURATION, m_overdriveTimer + 0.08f);
		}
	}

	void Tick(float dt)
	{
		if (m_combo > 0)
		{
			m_comboTimer -= dt;
			if (m_comboTimer <= 0.f)
			{
				m_combo = 0;
				m_comboTimer = 0.f;
			}
		}

		if (m_overdrive)
		{
			m_overdriveTimer -= dt;
			m_heat = std::clamp(m_overdriveTimer / OVERDRIVE_DURATION, 0.f, 1.f);
			if (m_overdriveTimer <= 0.f)
			{
				m_overdrive = false;
				m_overdriveTimer = 0.f;
				m_heat = 0.f;
			}
		}
		else if (m_heat > 0.f)
		{
			const float coolRate = (m_combo > 0) ? 0.025f : 0.09f;
			m_heat = std::max(0.f, m_heat - coolRate * dt);
		}
	}

	int GetCombo() const { return m_combo; }
	float GetHeat() const { return m_heat; }
	bool IsOverdrive() const { return m_overdrive; }

	float GetRewardMultiplier() const
	{
		const float comboBonus = std::min(2.0f, static_cast<float>(m_combo) * 0.04f);
		return 1.f + comboBonus + (m_overdrive ? 0.5f : 0.f);
	}

	float GetDamageMultiplier() const { return m_overdrive ? 1.45f : 1.f; }
	float GetFireRateMultiplier() const { return m_overdrive ? 1.65f : 1.f; }
	float GetFuelDrainScale() const { return m_overdrive ? 0.5f : 1.f; }

private:
	int m_combo = 0;
	float m_comboTimer = 0.f;
	float m_heat = 0.f;
	bool m_overdrive = false;
	float m_overdriveTimer = 0.f;
};
