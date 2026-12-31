#pragma once
#include <cstddef>
#include <the-engine/rendering-system/types/rendering_system_handles.h>



namespace TheEngine::RenderingSystem
{

	
	class ITransferManager
	{

	private:

	public:

		virtual void upload(const std::byte*, const size_t size, const BufferHandle targetBuffer, const size_t offset)=0;
		//virtual void queueUpload(std::byte*, const size_t size, const BufferHandle targetBuffer, size_t offset)=0;
		virtual void upload(const std::byte*, size_t size, const TextureHandle targetTexture) = 0;

	};



}