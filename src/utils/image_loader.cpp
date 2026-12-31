#include <the-engine/utils/image_loader.h>
#include <cassert>


#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#include <the-engine/platform/types/file.h>
#include<the-engine/platform/i_file_system.h>


namespace TheEngine
{

	static TheEngine::RenderingSystem::ResourceFormat getImageFormatFromSTB(int channels)
	{
		switch (channels)
		{
		case 1:
		{
			return TheEngine::RenderingSystem::ResourceFormat::R8_UNORM;
		}
		case 2:
		{
			return TheEngine::RenderingSystem::ResourceFormat::RG8_UNORM;
		}
		case 3:
		{
			//return TheEngine::RenderingSystem::ResourceFormat::;
			assert(false && "Not Supported STB Channel number");
		}
		case 4:
		{
			return TheEngine::RenderingSystem::ResourceFormat::RGBA8_UNORM;
		}
		default:
			assert(false && "Unknown STB Channel number");
			return TheEngine::RenderingSystem::ResourceFormat::RGBA8_UNORM;
		}
	}
	


	ImageLoader::ImageLoader(TheEngine::Platform::IFileSystem& fileSystem, TheEngine::RenderingSystem::ITextureManager& textureManager) :
		m_fileSystem(fileSystem),
		m_textureManager(textureManager)
	{
		
		stbi_set_flip_vertically_on_load(false);
	}


	ImageLoader::ImageHandles ImageLoader::loadTextureFile(const TheEngine::Platform::Path& path)
	{
		
	
		using namespace TheEngine::RenderingSystem;

		TheEngine::Platform::File file = m_fileSystem.open(path);



		int width, height, channels;


		unsigned char* stbiRawPixels = stbi_load_from_memory(
			reinterpret_cast<const stbi_uc*>(file.begin()),
			static_cast<int>(file.size()),
			&width, &height, &channels, 0
		);

		if (!stbiRawPixels) 
		{

			assert(false && stbi_failure_reason());

			return ImageHandles{};
		}



		TheEngine::RenderingSystem::TextureCreateInfo textureCreateInfo;
	
		textureCreateInfo.desc.width = width;
		textureCreateInfo.desc.height = height;
		textureCreateInfo.desc.depth = 1; // Need more thought here
		textureCreateInfo.desc.type = TextureType::TEXTURE_2D;

		const size_t imageSize{ static_cast<size_t>(width * height * channels) };//only for 8 bit per channel

		

		textureCreateInfo.desc.format = getImageFormatFromSTB(channels);
		textureCreateInfo.desc.usageFlags = TextureUsageFlags::IMAGE_USAGE_SAMPLED_BIT | TextureUsageFlags::IMAGE_USAGE_TRANSFER_DST_BIT;
		textureCreateInfo.makeBindless = true;
		textureCreateInfo.useSampler = true;

		//TRANSFER_DST
		//textureCreateInfo.initialLayout = TextureLayout::SHADER_READ_ONLY;

		const auto textureHandle = m_textureManager.createTexture(textureCreateInfo, reinterpret_cast<std::byte*>(stbiRawPixels), imageSize);

		stbi_image_free(stbiRawPixels);

		const auto bindlessSlotIndex = m_textureManager.getBindlessSlotIndex(textureHandle);

		ImageHandles imageHandles
		{
		.textureHandle = textureHandle,
		.bindlessSlotIndex = bindlessSlotIndex
		};

		return imageHandles;


	}


}