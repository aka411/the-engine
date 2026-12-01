#pragma once
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <cstddef>
#include <the-engine/rendering-system/types/texture.h>

namespace TheEngine::RenderingSystem
{


	class ITextureManager
	{

	private:

	public:

		ITextureManager() = default;
	
		virtual ~ITextureManager() = default;

		virtual TextureHandle createTexture(const TextureCreateInfo& info) = 0;
		virtual TextureHandle createTexture(const TextureCreateInfo& info, const std::byte* data, const size_t size) = 0;
		//virtual TextureHandle createTexture(const TextureCreateInfo& info, TheEngine::Memory::MemoryBlock&& initialData) = 0;

		virtual void destroyTexture(const TextureHandle& textureHandle) = 0;


	};


}