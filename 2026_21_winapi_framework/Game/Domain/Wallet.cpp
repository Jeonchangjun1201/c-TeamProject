#include "Game/Domain/Wallet.h"

void Wallet::Add(int64_t amount)
{
	if (amount > 0)
		m_money += amount;
}

bool Wallet::TrySpend(int64_t amount)
{
	if (amount < 0 || m_money < amount)
		return false;

	m_money -= amount;
	return true;
}

int64_t Wallet::GetMoney() const
{
	return m_money;
}
