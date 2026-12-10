
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_presentation_system.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>

#include <cassert>
#include <iostream>


namespace TheEngine::RenderingSystem::VulkanBackend
{

	void VulkanPresentationSystem::initialize(const size_t numOfFramesInFlight)
	{

		VulkanQueueCapability vulkanQueueCapability{};
		vulkanQueueCapability.setUnifiedQueue();

		m_presentationFrames.resize(numOfFramesInFlight);
		for (auto& frame : m_presentationFrames)
		{

			frame.vulkanCommandBuffer.emplace(m_vulkanRenderDevice.createVulkanCommandBuffer(
				VulkanCommandBufferPoolType::RESETTABLE,
				vulkanQueueCapability));

			frame.inFlightFence = m_vulkanRenderDevice.createVkFence(true);
			frame.imageAvailableSemaphore = m_vulkanRenderDevice.createVkSemaphore();
			frame.renderFinishedSemaphore = m_vulkanRenderDevice.createVkSemaphore();
		}



	}


	VulkanPresentationSystem::VulkanPresentationSystem(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice{ vulkanRenderDevice },
		m_vulkanSwapchainManager{ vulkanRenderDevice }
	{


	}



	void VulkanPresentationSystem::startFrame() 
	{

		const VkDevice& logicalDevice = m_vulkanRenderDevice.getVkDevice();


		if (vkWaitForFences(logicalDevice,
			1, &m_presentationFrames[m_currentFrame].inFlightFence,
			VK_TRUE, std::numeric_limits<uint64_t>::max()) != VK_SUCCESS)
		{
			assert(false && "Failed to wait for in-flight fence!");
		}


		// Reset the fence now that we know the previous frame is complete.
		vkResetFences(logicalDevice, 1, &m_presentationFrames[m_currentFrame].inFlightFence);



		VkResult acquireResult = vkAcquireNextImageKHR(
			logicalDevice, m_vulkanSwapchainManager.getVkSwapchainKHR(),//------>(2)
			std::numeric_limits<uint64_t>::max(),
			m_presentationFrames[m_currentFrame].imageAvailableSemaphore,
			VK_NULL_HANDLE,
			&m_currentAcquiredImageIndex);

		if (acquireResult != VK_SUCCESS && acquireResult != VK_SUBOPTIMAL_KHR)
		{
			throw std::runtime_error("Failed to acquire swap chain image!");
		}


		VulkanCommandBuffer& commandBuffer = *m_presentationFrames[m_currentFrame].vulkanCommandBuffer;

		commandBuffer.reset();
	}

	const int VulkanPresentationSystem::getCurrentFrameIndex() const
	{
		return m_currentFrame;
	}
	
	const int VulkanPresentationSystem::getTotalNumberOfFrames() const
	{
		return m_vulkanSwapchainManager.getSwapchainCount();
	}
	
	//Implcity know which frame its from 
	ICommandBuffer& VulkanPresentationSystem::getRenderCommandBuffer()
	{

		return m_presentationFrames[m_currentFrame].vulkanCommandBuffer.value();
	}

	void VulkanPresentationSystem::submitRenderCommandBuffer(ICommandBuffer& commandBuffer)
	{

		VulkanCommandBuffer& vulkanCommandBuffer = dynamic_cast<VulkanCommandBuffer&>(commandBuffer);


		vulkanCommandBuffer.endRendering();


		auto swapChain = m_vulkanSwapchainManager.getVulkanImageViewCombinedSwapchain(m_currentAcquiredImageIndex);

		vulkanCommandBuffer.insertImageBarrier(
			swapChain.image,
			swapChain.imageView,
			TextureLayout::COLOR_ATTACHMENT,
			TextureLayout::PRESENT_SRC);
		

		vulkanCommandBuffer.endCommandBuffer();



		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

		//To wait for image to be available
		VkSemaphore waitSemaphores[] = { m_presentationFrames[m_currentFrame].imageAvailableSemaphore };
		VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
		submitInfo.waitSemaphoreCount = 1;
		submitInfo.pWaitSemaphores = waitSemaphores;
		submitInfo.pWaitDstStageMask = waitStages;

		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &vulkanCommandBuffer.getVkCommandBuffer();


		// To Signal Render Complete
		VkSemaphore signalSemaphores[] = { m_presentationFrames[m_currentFrame].renderFinishedSemaphore };

		submitInfo.signalSemaphoreCount = 1;
		submitInfo.pSignalSemaphores = signalSemaphores;


		//The fence added here is to be waited on before resetting command buffer
		if (vkQueueSubmit(vulkanCommandBuffer.getVulkanTargetQueue(), 1, &submitInfo, m_presentationFrames[m_currentFrame].inFlightFence) != VK_SUCCESS)
		{
			assert(false && "Failed to submit draw command buffer!");
		}






		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

		// Wait for the render-finished semaphore before presenting.
		presentInfo.waitSemaphoreCount = 1;
		presentInfo.pWaitSemaphores = signalSemaphores;

		presentInfo.swapchainCount = 1;
		presentInfo.pSwapchains = &m_vulkanSwapchainManager.getVkSwapchainKHR();
		presentInfo.pImageIndices = &m_currentAcquiredImageIndex;
		presentInfo.pResults = nullptr; // Optional





		VkResult result = vkQueuePresentKHR(vulkanCommandBuffer.getVulkanTargetQueue(), &presentInfo);


		if (result != VK_SUCCESS)
		{
			//if it fails due  to window resize i cant do anything till i get new dimensions ,
			//which the render system needs to give to presentation system
			std::cout << "Presentation System : Presentation failed, but ignored" << std::endl;
		}


	}

	void VulkanPresentationSystem::endFrame()
	{
		++m_currentFrame;
		m_currentFrame = m_currentFrame % m_vulkanSwapchainManager.getSwapchainCount();
	}
	
	VkImageView VulkanPresentationSystem::getVkSwapchainImageView()
	{
		return m_vulkanSwapchainManager.getVulkanImageViewCombinedSwapchain(m_currentAcquiredImageIndex).imageView;
	}

	VkImage VulkanPresentationSystem::getVkSwapchainImage()
	{
		return m_vulkanSwapchainManager.getVulkanImageViewCombinedSwapchain(m_currentAcquiredImageIndex).image;
	}

	void VulkanPresentationSystem::onWindowCreate(const WindowExtent& windowExtent)
	{

		m_vulkanSwapchainManager.createSwapchain(windowExtent.framebuffer.width, windowExtent.framebuffer.height);
		if (!m_isInitialized)
		{
			initialize(m_vulkanSwapchainManager.getSwapchainCount());
			m_isInitialized = true;
		}
	}

	void VulkanPresentationSystem::onWindowResize(const WindowExtent& windowExtent)
	{
		m_vulkanSwapchainManager.createSwapchain(windowExtent.framebuffer.width, windowExtent.framebuffer.height);
	}
	void VulkanPresentationSystem::onWindowDestroy()
	{
		assert(false && "To do");
	}
	
}