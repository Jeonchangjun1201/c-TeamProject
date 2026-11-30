#include "Game/Domain/Wallet.h"
#include <algorithm>

void Wallet::Add(Currency currency, int64_t amount)
{
	if (amount <= 0)
		return;
	auto& slot = m_amounts[ToIndex(currency)];
	slot += amount;
	m_onChanged.Emit(currency, slot);
}

bool Wallet::TrySpend(Currency currency, int64_t amount)
{
	if (amount < 0)
		return false;
	auto& slot = m_amounts[ToIndex(currency)];
	if (slot < amount)
		return false;
	slot -= amount;
	m_onChanged.Emit(currency, slot);
	return true;
}

int64_t Wallet::Get(Currency currency) const
{
	return m_amounts[ToIndex(currency)];
}

void Wallet::SetRaw(const std::array<int64_t, ToIndex(Currency::Count)>& amounts)
{
	for (size_t i = 0; i < m_amounts.size(); ++i)
	{
		m_amounts[i] = std::max<int64_t>(0, amounts[i]);
	}
}
