#pragma once
#include <volk.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{

	struct VulkanBufferBarrier
	{
		VkPipelineStageFlags2 stageMask;
		VkAccessFlags2 accessMask;
	};

}