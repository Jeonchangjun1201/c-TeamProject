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

<<<<<<< Updated upstream
	if (loaded.magic != SAVE_DATA_MAGIC || loaded.version != SAVE_DATA_VERSION)
=======
	if (loaded.magic != SAVE_DATA_MAGIC)
		return false;

	if (loaded.version == 2)
	{
		loaded.money = std::max<int64_t>(0, loaded.money);
		for (int64_t balance : loaded.reservedWallet)
		{
			const int64_t room = (std::numeric_limits<int64_t>::max)() - loaded.money;
			loaded.money += std::clamp<int64_t>(balance, 0, room);
		}
		loaded.reservedWallet = {};
		loaded.version = 3;
	}
	if (loaded.version == 3)
	{
		// v3 -> v4: codex / special cores 슬롯 추가 (이미 0 초기화됨)
		loaded.specialCoresCollected = 0;
		loaded.mineralCodex = {};
		loaded.version = SAVE_DATA_VERSION;
	}
	if (loaded.version != SAVE_DATA_VERSION)
>>>>>>> Stashed changes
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
