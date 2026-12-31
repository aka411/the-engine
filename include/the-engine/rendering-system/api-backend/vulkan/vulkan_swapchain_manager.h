#pragma once
#include <volk.h>
#include <vector>


namespace TheEngine::RenderingSystem::VulkanBackend
{
	//OWNER : VulkanPresentationSystem


	class VulkanRenderDevice;
	class VulkanSwapchainManager
	{

	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		VkSwapchainKHR m_vkSwapchainKHR{ VK_NULL_HANDLE };

		std::vector<VkImage> m_swapchainVkImages;// NOT OWNER, OS IS OWNER!!!
		std::vector<VkImageView> m_swapchainVkImageViews;//OWNER, WE HAVE TO MANAGE ITS LIFE


		int m_currentImageAquiredIndex{ 0 };


		//cleanup
		void destroyVkSurfaceKHR(VkSurfaceKHR vkSurfaceKHR);
		void destroyVkSwapchainKHR(VkSwapchainKHR vkSwapchainKHR);
		void destroySwapchainImageViews(std::vector<VkImageView>& vkImageViews);


		VkSurfaceCapabilitiesKHR getVkSurfaceCapabilitiesKHR();
		VkSwapchainKHR createVkSwapchainKHR(VkSwapchainKHR oldVkSwapchainKHR, const int width, const int height, const int imageCount);//old VkSwapchainKHR will be destroyed inside this

		void getSwapchainVkImage(VkSwapchainKHR vkSwapchainKHR, std::vector<VkImage>& swapchainVkImages);
		void createSwapchainImageViews(std::vector<VkImage>& swapchainVkImages, std::vector<VkImageView>& wapchainVkImageViews);


	public:

		VulkanSwapchainManager(VulkanRenderDevice& vulkanRenderDevice);

		~VulkanSwapchainManager();

		//Format also
		void createSwapchain(const uint32_t physicalWidth, const uint32_t physicalHeigth);
		const size_t getSwapchainCount() const { return m_swapchainVkImages.size(); }

		struct VulkanImageViewCombined
		{
			VkImage image{ VK_NULL_HANDLE };
			VkImageView imageView{ VK_NULL_HANDLE };
			//VkFormat imageFormat = VK_FORMAT_UNDEFINED;
		};
		//Note : can become stale, dont store
		VulkanImageViewCombined getVulkanImageViewCombinedSwapchain(int aquiredImageViewindex) const;

		//Note : can become stale, dont store
		const VkSwapchainKHR& getVkSwapchainKHR() const;


	};






}