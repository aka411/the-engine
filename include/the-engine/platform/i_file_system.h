#pragma once
#include <the-engine/platform/types/file.h>
#include <the-engine/platform/types/path.h>

namespace TheEngine::Platform
{

	class IFileSystem
	{
	private:

	public:

		virtual File open(const Path& path) = 0;
		virtual size_t getFileSize(const Path& path) = 0;
	};

}