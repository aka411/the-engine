#include <the-engine/utils/image_loader.h>
#include <cassert>


#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#include <the-engine/platform/types/file.h>
#include<the-engine/platform/i_file_system.h>


namespace TheEngine
{


	ImageLoader::ImageLoader(TheEngine::Platform::IFileSystem& fileSystem) :
		m_fileSystem(fileSystem)
	{
		stbi_set_flip_vertically_on_load(true);
	}


	TheEngine::RenderingSystem::TextureCreateInfo ImageLoader::loadTextureFile(const TheEngine::Platform::Path& path, std::vector<std::byte>& data)
	{
		
	
		using namespace TheEngine::RenderingSystem;

		TheEngine::Platform::File file = m_fileSystem.open(path);



		int width, height, channels;


		unsigned char* stbiRawPixels = stbi_load_from_memory(
			reinterpret_cast<const stbi_uc*>(file.begin()),
			static_cast<int>(file.size()),
			&width, &height, &channels, STBI_rgb_alpha
		);

		if (!stbiRawPixels) 
		{

			assert(false && stbi_failure_reason());

			return TheEngine::RenderingSystem::TextureCreateInfo{};
		}



		TheEngine::RenderingSystem::TextureCreateInfo textureCreateInfo;
	
		textureCreateInfo.desc.width = width;
		textureCreateInfo.desc.height = height;
		textureCreateInfo.desc.depth = 1; // Need more thought here
		textureCreateInfo.desc.type = TextureType::TEXTURE_2D;

		const size_t imageSize{ static_cast<size_t>(width * height * channels) };
		data.resize(imageSize);
		memcpy(data.data(), stbiRawPixels, imageSize);
		

		textureCreateInfo.desc.format = ResourceFormat::RGBA8_UNORM;//TODO : Don't hardcode
		textureCreateInfo.desc.usageFlags = TextureUsageFlags::IMAGE_USAGE_SAMPLED_BIT | TextureUsageFlags::IMAGE_USAGE_TRANSFER_DST_BIT;



		stbi_image_free(stbiRawPixels);

		return textureCreateInfo;


	}


}