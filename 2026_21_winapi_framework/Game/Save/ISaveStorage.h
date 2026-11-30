#pragma once
#include "Game/Save/SaveData.h"

class ISaveStorage
{
public:
	virtual ~ISaveStorage() = default;
	virtual bool Load(SaveData& outData) const = 0;
	virtual bool Save(const SaveData& data) const = 0;
};
