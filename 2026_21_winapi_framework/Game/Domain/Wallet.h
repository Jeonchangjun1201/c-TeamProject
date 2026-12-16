#pragma once
#include <cstdint>

class Wallet
{
public:
	void Add(int64_t amount);
	bool TrySpend(int64_t amount);
	int64_t GetMoney() const;

private:
	int64_t m_money = 0;
};
