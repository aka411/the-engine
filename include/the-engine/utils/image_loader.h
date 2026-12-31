#pragma once
#include <the-engine/rendering-system/types/texture.h>
#include <vector>
#include <cstddef>
#include <the-engine/rendering-system/rhi/i_texture_manager.h>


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
		TheEngine::RenderingSystem::ITextureManager& m_textureManager;

	public:

		ImageLoader(TheEngine::Platform::IFileSystem& fileSystem, TheEngine::RenderingSystem::ITextureManager& textureManager);//file system
		struct ImageHandles
		{
			TheEngine::RenderingSystem::TextureHandle textureHandle{};
			uint64_t bindlessSlotIndex{};
		};
		ImageHandles loadTextureFile(const TheEngine::Platform::Path& path);
	};

}
