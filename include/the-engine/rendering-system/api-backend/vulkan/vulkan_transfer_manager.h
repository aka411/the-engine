#pragma once
#include <the-engine/rendering-system/rhi/i_transfer_manager.h>
#include <volk.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer.h>
#include <optional>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_buffer_manager.h>
#include <the-engine/rendering-system/types/buffer.h>
#include<cstddef>

namespace TheEngine::RenderingSystem::VulkanBackend
{

	class VulkanTransferManager final : public ITransferManager
	{
	private:


		VulkanRenderDevice& m_vulkanRenderDevice;


		struct TransferFrame
		{
			VulkanBuffer vulkanStagingBuffer{};
			BufferHandle stagingBufferHandle{};

			VkFence inFlightFence{};           // CPU - GPU 
			//VkSemaphore transferCompeleteSemaphore{};   // GPU - GPU

			std::optional<VulkanCommandBuffer> vulkanCommandBuffer;

			bool isFree{ true };
		};

		TransferFrame m_transferFrame{};


		void submit(TransferFrame& transferFrame);
		void recordCopyCommmand(TransferFrame& transferFrame,VkBuffer srcVkBuffer, const size_t srcOffset, VkBuffer dstVkBuffer, const size_t dstOffset,const size_t size);

		void waitForCommandBufferToBeFree();


	public:

		VulkanTransferManager(VulkanRenderDevice& vulkanRenderDevice);

		void upload(const std::byte* srcDataPtr, const size_t size, const BufferHandle targetBuffer, const size_t offset) override;
		void upload(const std::byte* srcDataPtr,  size_t size, const TextureHandle targetTexture) override;

	};

}