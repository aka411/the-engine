#include <the-engine/rendering-system/api-backend/vulkan/vulkan_swapchain_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{




	void VulkanSwapchainManager::destroyVkSurfaceKHR(VkSurfaceKHR vkSurfaceKHR)
	{
		vkDestroySurfaceKHR(m_vulkanRenderDevice.getVkInstance(), vkSurfaceKHR, nullptr);
	}

	void VulkanSwapchainManager::destroyVkSwapchainKHR(VkSwapchainKHR vkSwapchainKHR)
	{
		// Only destroy the old one AFTER the new one is successfully created if surface is same
		//else dont reuse
		if (vkSwapchainKHR != VK_NULL_HANDLE)
		{
			vkDestroySwapchainKHR(m_vulkanRenderDevice.getVkDevice(), vkSwapchainKHR, nullptr);
		}
	}

	void VulkanSwapchainManager::destroySwapchainImageViews(std::vector<VkImageView>& vkImageViews)
	{


		for (auto& imageView : vkImageViews)
		{
			//Check for failure
			vkDestroyImageView(m_vulkanRenderDevice.getVkDevice(), imageView, nullptr);
		}



		vkImageViews.resize(0); // Bad design??

	}

	VkSurfaceCapabilitiesKHR VulkanSwapchainManager::getVkSurfaceCapabilitiesKHR()
	{
		VkSurfaceCapabilitiesKHR vkSurfaceCapabilitiesKHR{};
	
		vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_vulkanRenderDevice.getVkPhysicalDevice(),m_vulkanRenderDevice.getVkSurfaceKHR(), &vkSurfaceCapabilitiesKHR);
		return vkSurfaceCapabilitiesKHR;
	}

	VkSwapchainKHR VulkanSwapchainManager::createVkSwapchainKHR(VkSwapchainKHR oldVkSwapchainKHR, const int width, const int height, const int imageCount)
	{



		VkSwapchainCreateInfoKHR createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;

		createInfo.surface = m_vulkanRenderDevice.getVkSurfaceKHR();

		createInfo.minImageCount = imageCount;
		createInfo.imageFormat = VK_FORMAT_R8G8B8A8_SRGB; //TODO : Dont hardcode this
		createInfo.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR; //TODO : Dont hardcode this

		createInfo.imageExtent = { (unsigned int)(width),(unsigned int)(height) };

		createInfo.imageArrayLayers = 1;
		createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

		createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		createInfo.preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
		createInfo.compositeAlpha = (getVkSurfaceCapabilitiesKHR().supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR)? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR : VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;// ;
		createInfo.presentMode = VK_PRESENT_MODE_FIFO_KHR; // vsync //TODO : Dont hardcode this

		createInfo.clipped = VK_TRUE;

		createInfo.oldSwapchain = oldVkSwapchainKHR;

		VkSwapchainKHR newVkSwapchainKHR;

		if (vkCreateSwapchainKHR(m_vulkanRenderDevice.getVkDevice(), &createInfo, nullptr, &newVkSwapchainKHR) != VK_SUCCESS) 
		{
			throw std::runtime_error("failed to create swap chain!");
		}

		return newVkSwapchainKHR;
	}





	void VulkanSwapchainManager::getSwapchainVkImage(VkSwapchainKHR vkSwapchainKHR, std::vector<VkImage>& swapchainVkImages)
	{
		uint32_t imageCount{ 0 };

		vkGetSwapchainImagesKHR(m_vulkanRenderDevice.getVkDevice(), vkSwapchainKHR, &imageCount, nullptr);

		swapchainVkImages.resize(imageCount);

		auto result = vkGetSwapchainImagesKHR(m_vulkanRenderDevice.getVkDevice(), vkSwapchainKHR, &imageCount, swapchainVkImages.data());

		if (result != VK_SUCCESS)
		{
			throw std::runtime_error("failed to get swap chain images!");
		}


	}




	void VulkanSwapchainManager::createSwapchainImageViews(std::vector<VkImage>& swapchainVkImages, std::vector<VkImageView>& swapchainVkImageViews)
	{
		const size_t imgCount{ swapchainVkImages.size() };


		swapchainVkImageViews.resize(imgCount);

		for (size_t i = 0; i < swapchainVkImages.size(); i++)
		{
			VkImageViewCreateInfo viewInfo{};
			viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
			viewInfo.image = swapchainVkImages[i];
			viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
			viewInfo.format = VK_FORMAT_R8G8B8A8_SRGB; //TODO : Dont hardcode this
			viewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
			viewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
			viewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
			viewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
			viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			viewInfo.subresourceRange.baseMipLevel = 0;
			viewInfo.subresourceRange.levelCount = 1;
			viewInfo.subresourceRange.baseArrayLayer = 0;
			viewInfo.subresourceRange.layerCount = 1;
		

			if (vkCreateImageView(m_vulkanRenderDevice.getVkDevice(), &viewInfo, nullptr, &swapchainVkImageViews[i]) != VK_SUCCESS)
			{
				throw std::runtime_error("failed to create image views!");
			}
		}

	}


	VulkanSwapchainManager::VulkanSwapchainManager(VulkanRenderDevice& vulkanRenderDevice):
		m_vulkanRenderDevice(vulkanRenderDevice)
	{



	}

	VulkanSwapchainManager::~VulkanSwapchainManager()
	{

		//TODO : cleanup VkSwapchainKHR and ImageViews , DO NOT DESTROY Swapchain VkImage
		vkDeviceWaitIdle(m_vulkanRenderDevice.getVkDevice());

		destroySwapchainImageViews(m_swapchainVkImageViews);
		vkDestroySwapchainKHR(m_vulkanRenderDevice.getVkDevice(), m_vkSwapchainKHR, nullptr);

	}



	void VulkanSwapchainManager::createSwapchain(const uint32_t physicalWidth, const uint32_t physicalHeigth)
	{

		// Note: Do not destroy swapchainImage we are not owners.
		// Note : Destroy swapchainImangeViews we are owners.
		destroySwapchainImageViews(m_swapchainVkImageViews);

		//passing the old one for optimization
		//We need to check if old surface is equal to new surface 
		VkSwapchainKHR oldSwapchain{ m_vkSwapchainKHR };
		if (m_vulkanRenderDevice.recreateVkSurfaceKHR())
		{
			destroyVkSwapchainKHR(oldSwapchain);
			oldSwapchain = VK_NULL_HANDLE;
			destroyVkSurfaceKHR(m_vulkanRenderDevice.createVkSurfaceKHR());
			m_vulkanRenderDevice.createVkSurfaceKHR();
			m_vkSwapchainKHR = createVkSwapchainKHR(oldSwapchain, physicalWidth, physicalHeigth, getVkSurfaceCapabilitiesKHR().minImageCount);//this method will take care of old swapchain handle

		}
		else
		{
			oldSwapchain = m_vkSwapchainKHR;
			m_vkSwapchainKHR = createVkSwapchainKHR(oldSwapchain, physicalWidth, physicalHeigth, getVkSurfaceCapabilitiesKHR().minImageCount);//this method will take care of old swapchain handle
			destroyVkSwapchainKHR(oldSwapchain);
		}
		


		//create new ones
		getSwapchainVkImage(m_vkSwapchainKHR, m_swapchainVkImages);
		createSwapchainImageViews(m_swapchainVkImages,m_swapchainVkImageViews);
	}



	const VkSwapchainKHR& VulkanSwapchainManager::getVkSwapchainKHR() const
	{
		return m_vkSwapchainKHR;
	}


	VulkanSwapchainManager::VulkanImageViewCombined VulkanSwapchainManager::getVulkanImageViewCombinedSwapchain(int aquiredImageViewindex) const
	{

		return VulkanImageViewCombined{ m_swapchainVkImages[aquiredImageViewindex], m_swapchainVkImageViews[aquiredImageViewindex] };
	}


}