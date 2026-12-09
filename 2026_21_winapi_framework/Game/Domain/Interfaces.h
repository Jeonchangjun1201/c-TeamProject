#pragma once
#include <cstdint>
#include "Game/Common/GameTypes.h"

class IStatReader
{
public:
	virtual ~IStatReader() = default;
	virtual float Get(StatId id) const = 0;
};

class IFeatureFlags
{
public:
	virtual ~IFeatureFlags() = default;
	virtual bool Has(FeatureId id) const = 0;
};

class IWallet
{
public:
	virtual ~IWallet() = default;
	virtual void Add(int64_t amount) = 0;
	virtual bool TrySpend(int64_t amount) = 0;
	virtual int64_t GetMoney() const = 0;
};
