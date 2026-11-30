#include "pch.h"
#include "Game/Save/SaveFile.h"
#include <fstream>

SaveFile::SaveFile(std::filesystem::path filePath)
	: m_filePath(std::move(filePath))
{
}

bool SaveFile::Load(SaveData& outData) const
{
	std::error_code ec;
	if (!std::filesystem::exists(m_filePath, ec))
		return false;

	std::ifstream file(m_filePath, std::ios::binary);
	if (!file.is_open())
		return false;

	SaveData loaded{};
	file.read(reinterpret_cast<char*>(&loaded), sizeof(SaveData));
	if (!file || file.gcount() != sizeof(SaveData))
		return false;

	if (loaded.magic != SAVE_DATA_MAGIC || loaded.version != SAVE_DATA_VERSION)
		return false;

	outData = loaded;
	return true;
}

bool SaveFile::Save(const SaveData& data) const
{
	std::error_code ec;
	if (m_filePath.has_parent_path())
		std::filesystem::create_directories(m_filePath.parent_path(), ec);

	std::ofstream file(m_filePath, std::ios::binary | std::ios::trunc);
	if (!file.is_open())
		return false;

	file.write(reinterpret_cast<const char*>(&data), sizeof(SaveData));
	return file.good();
}
