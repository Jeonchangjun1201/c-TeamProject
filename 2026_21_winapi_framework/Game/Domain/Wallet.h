#pragma once
#include <array>
#include "Game/Domain/Interfaces.h"

class Wallet final : public IWallet
{
public:
<<<<<<< Updated upstream
	void Add(Currency currency, int64_t amount) override;
	bool TrySpend(Currency currency, int64_t amount) override;
	int64_t Get(Currency currency) const override;
	Signal<Currency, int64_t>& OnChanged() override { return m_onChanged; }

	void SetRaw(const std::array<int64_t, ToIndex(Currency::Count)>& amounts);
	const std::array<int64_t, ToIndex(Currency::Count)>& Raw() const { return m_amounts; }
=======
	void Add(int64_t amount) override;
	bool TrySpend(int64_t amount) override;
	int64_t GetMoney() const override;
	void SetMoney(int64_t amount) { m_money = amount < 0 ? 0 : amount; }
>>>>>>> Stashed changes

private:
	std::array<int64_t, ToIndex(Currency::Count)> m_amounts{};
	Signal<Currency, int64_t> m_onChanged;
};
