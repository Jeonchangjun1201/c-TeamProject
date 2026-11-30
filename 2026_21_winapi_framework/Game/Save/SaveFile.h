#pragma once
#include <filesystem>
#include "Game/Save/ISaveStorage.h"

class SaveFile final : public ISaveStorage
{
public:
	explicit SaveFile(std::filesystem::path filePath);

	bool Load(SaveData& outData) const override;
	bool Save(const SaveData& data) const override;

	const std::filesystem::path& GetPath() const { return m_filePath; }

private:
	std::filesystem::path m_filePath;
};
