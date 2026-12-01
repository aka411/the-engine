#pragma once
#include <the-engine/rendering-system/rhi/i_presentation_system.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_swapchain_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer.h>

#include <optional>
#include <array>

namespace TheEngine::RenderingSystem::VulkanBackend
{



	class VulkanRenderDevice;
	class VulkanPresentationSystem final : public IPresentationSystem
	{

	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		VulkanSwapchainManager m_vulkanSwapchainManager;


		struct PresentationFrame
		{


			// Per-frame sync objects
			VkFence inFlightFence{};           // CPU waits for GPU to finish this frame, for command buffer
			VkSemaphore imageAvailableSemaphore{};   // GPU waits for swapchain image to be ready
			VkSemaphore renderFinishedSemaphore{};   // GPU waits for rendering to finish before presenting


			std::optional<VulkanCommandBuffer> vulkanCommandBuffer;
		};


		std::vector<PresentationFrame> m_presentationFrames;



		uint32_t m_currentFrame{ 0 };

		uint32_t m_currentAcquiredImageIndex{ 0 };


		bool m_isInitialized{ false };
		void initialize(const size_t numOfFramesInFlight);

	public:


		VulkanPresentationSystem(VulkanRenderDevice& vulkanRenderDevice);




		~VulkanPresentationSystem() = default;

		void startFrame() override;

		const int getCurrentFrameIndex() const override;
		const int getTotalNumberOfFrames() const override;

		//Implcity know which frame its from 
		ICommandBuffer& getRenderCommandBuffer() override;
		void submitRenderCommandBuffer(ICommandBuffer& commandBuffer) override;

		void endFrame() override;


		VkImageView getVkSwapchainImageView();
		VkImage getVkSwapchainImage();

		// Window Controls
		void onWindowCreate(const WindowExtent& windowExtent) override;
		void onWindowResize(const WindowExtent& windowExtent) override;
		void onWindowDestroy() override;
	};


}