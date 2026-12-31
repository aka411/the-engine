#pragma once
#include <the-engine/platform/i_file_system.h>
#include <string>

namespace TheEngine::Platform
{
	class WindowsFileSystem final : public IFileSystem
	{
	private:

		std::string m_baseAssetFolderPath{};
		std::string m_pathBuffer{};

		File mapFile(const Path& path);

	public:

		WindowsFileSystem(std::string_view baseAssetFolderPath);

		virtual File open(const Path& path) override;
		virtual size_t getFileSize(const Path& path) override;
	};


}