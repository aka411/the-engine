#pragma once
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/buffer.h>


namespace TheEngine::RenderingSystem
{

	class IBufferManager
	{

	private:

	public:

		IBufferManager() = default;
		virtual ~IBufferManager() = default;

		virtual const BufferHandle createBuffer(const BufferCreateInfo& bufferCreateInfo) = 0;
		virtual void destroyBuffer(const BufferHandle& bufferHandle) = 0;


	};

}