#pragma once
#include <the-engine/rendering-system/types/texture.h>
#include <vector>
#include <cstddef>


namespace TheEngine::Platform
{
	class Path;
	class IFileSystem;
}


namespace TheEngine
{


	class ImageLoader
	{
	private:

		TheEngine::Platform::IFileSystem& m_fileSystem;

	public:

		ImageLoader(TheEngine::Platform::IFileSystem& fileSystem);//file system

		TheEngine::RenderingSystem::TextureCreateInfo loadTextureFile(const TheEngine::Platform::Path& path, std::vector<std::byte>& data);
	};

}
