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
		/*
		struct QueuedTransfer
		{
			std::byte* data{ nullptr };
			size_t size{ 0 };
		};
		std::vector<QueuedTransfer> m_queuedTransfers;
		*/

		VulkanRenderDevice& m_vulkanRenderDevice;

		VulkanBuffer m_vulkanStagingBuffer{};
		BufferHandle m_stagingBufferHandle{};
		size_t m_currentStagingOffset{ 0 };
		//std::mutex stagingBufferMutex{};


		struct TransferFrame
		{

			VkFence inFlightFence{};           // CPU - GPU 
			VkSemaphore transferCompeleteSemaphore{};   // GPU - GPU

			std::optional<VulkanCommandBuffer> vulkanCommandBuffer;
		};

		TransferFrame transferFrame{};


		void submit(TransferFrame& transferFrame);
		void recordCopyCommmand(TransferFrame& transferFrame,VkBuffer srcVkBuffer, const size_t srcOffset, VkBuffer dstVkBuffer, const size_t dstOffset,const size_t size);
		bool allocateInstagingBuffer(size_t& offset, const size_t size);
	public:

		VulkanTransferManager(VulkanRenderDevice& vulkanRenderDevice);

		void upload(const std::byte* srcDataPtr, const size_t size, const BufferHandle targetBuffer, const size_t offset) override;
		void upload(std::byte*, const size_t size, const TextureHandle targetTexture) override;

	};

}