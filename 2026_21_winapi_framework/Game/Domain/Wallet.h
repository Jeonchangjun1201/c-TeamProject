#pragma once
#include <array>
#include "Game/Domain/Interfaces.h"

class Wallet final : public IWallet
{
public:
	void Add(int64_t amount) override;
	bool TrySpend(int64_t amount) override;
	int64_t GetMoney() const override;

private:
	int64_t m_money = 0;
};
