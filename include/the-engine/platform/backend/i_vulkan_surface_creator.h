#pragma once
#include <volk.h>

namespace TheEngine::Platform
{

	class IVulkanSurfaceCreator
	{

	public:

		virtual VkSurfaceKHR createVkSurfaceKHR(VkInstance vkInstance) = 0;
	};

}