#pragma once
#include <cstdint>
#include "Game/Common/GameTypes.h"
#include "Game/Common/Signal.h"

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
	virtual void Add(Currency currency, int64_t amount) = 0;
	virtual bool TrySpend(Currency currency, int64_t amount) = 0;
	virtual int64_t Get(Currency currency) const = 0;
	virtual Signal<Currency, int64_t>& OnChanged() = 0;
};
