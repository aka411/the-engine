#include <the-engine/rendering-system/api-backend/vulkan/vulkan_transfer_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>



namespace TheEngine::RenderingSystem::VulkanBackend
{


	void VulkanTransferManager::submit(TransferFrame& transferFrame)
	{

		//Flush exit condition -> (1) All requests completed AND (2) CommandBuffer Free
		//No flush exit condition -> (1) CommandBuffer in use (2) allocator OOM 

		auto& vulkanCommandBuffer = transferFrame.vulkanCommandBuffer;
		vulkanCommandBuffer->endCommandBuffer();


		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &vulkanCommandBuffer->getVkCommandBuffer();

		// No need to wait on anything
		submitInfo.waitSemaphoreCount = 0;
		submitInfo.pWaitSemaphores = nullptr;
		submitInfo.pWaitDstStageMask = nullptr;

		//No need to signal anything else on GPU
		submitInfo.signalSemaphoreCount = 0;
		submitInfo.pSignalSemaphores = nullptr;

		vkResetFences(m_vulkanRenderDevice.getVkDevice(), 1, &transferFrame.inFlightFence);

		VkResult submitResult = vkQueueSubmit(vulkanCommandBuffer->getVulkanTargetQueue(), 1, &submitInfo, transferFrame.inFlightFence);
		if (!(submitResult == VK_SUCCESS))
		{
			assert(false && "Failed to submit transfer command buffer");
		}

		return;
	}





	void VulkanTransferManager::recordCopyCommmand(TransferFrame& transferFrame, VkBuffer srcVkBuffer, const size_t srcOffset, VkBuffer dstVkBuffer, const size_t dstOffset, const size_t size)
	{

		if (!transferFrame.vulkanCommandBuffer->isRecording())
		{
			//When not excecuting also
			//m_fencedCommandBuffer.m_bufferSubAllocator->reset();
			transferFrame.vulkanCommandBuffer->beginCommandBuffer();
		}


		//Copy Command
		VkBufferCopy copyRegion{};
		copyRegion.srcOffset = srcOffset;
		copyRegion.dstOffset = dstOffset;
		copyRegion.size = size;


		vkCmdCopyBuffer(transferFrame.vulkanCommandBuffer->getVkCommandBuffer(), srcVkBuffer, dstVkBuffer, 1, &copyRegion);



		VkBufferMemoryBarrier2 bufferBarrier{};
		bufferBarrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2;
		bufferBarrier.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
		bufferBarrier.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;

		// TODO : Fine grain this later
		bufferBarrier.dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT |
			VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT |
			VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT |
			VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;

		bufferBarrier.dstAccessMask = VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT |
			VK_ACCESS_2_INDEX_READ_BIT |
			VK_ACCESS_2_UNIFORM_READ_BIT |
			VK_ACCESS_2_SHADER_READ_BIT;



		bufferBarrier.buffer = dstVkBuffer;
		bufferBarrier.offset = dstOffset;
		bufferBarrier.size = size;

		bufferBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		bufferBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

		VkDependencyInfo dependencyInfo{};
		dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dependencyInfo.bufferMemoryBarrierCount = 1;
		dependencyInfo.pBufferMemoryBarriers = &bufferBarrier;

		vkCmdPipelineBarrier2(transferFrame.vulkanCommandBuffer->getVkCommandBuffer(), &dependencyInfo);
	}

	bool VulkanTransferManager::allocateInstagingBuffer(size_t& offset, const size_t size)
	{
		auto& vulkanBuffer = m_vulkanRenderDevice.getVulkanBufferManager().getVulkanBuffer(m_stagingBufferHandle);

		if (m_currentStagingOffset + size <= m_vulkanStagingBuffer.bufferCreateInfo.size)
		{
			return false;
		}

		offset = m_currentStagingOffset;
		m_currentStagingOffset += size;
		return true;
	}


	VulkanTransferManager::VulkanTransferManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice)
	{

		VulkanQueueCapability vulkanQueueCapability{};
		vulkanQueueCapability.setUnifiedQueue();

		transferFrame.vulkanCommandBuffer.emplace(m_vulkanRenderDevice.createVulkanCommandBuffer(
			VulkanCommandBufferPoolType::RESETTABLE,
			vulkanQueueCapability));

		transferFrame.inFlightFence = m_vulkanRenderDevice.createVkFence(true);
		transferFrame.transferCompeleteSemaphore = m_vulkanRenderDevice.createVkSemaphore();



	}




	void VulkanTransferManager::upload(const std::byte* srcDataPtr, const size_t size, const BufferHandle targetBuffer, const size_t offset)
	{

		//staging buffer not enough
		//command buffer in excecution
		//
		auto vulkanBuffer = m_vulkanRenderDevice.getVulkanBufferManager().getVulkanBuffer(targetBuffer);

		assert(offset + size < vulkanBuffer.bufferCreateInfo.size && "Out Of bounds write");

		if (vulkanBuffer.bufferCreateInfo.memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_VISIBLE_BIT) && vulkanBuffer.ptr)
		{
			auto dstPtr = static_cast<std::byte*>(vulkanBuffer.ptr) + offset;

			memcpy(dstPtr, srcDataPtr, size);

			if (!vulkanBuffer.bufferCreateInfo.memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_COHERENT_BIT))
			{
				vmaFlushAllocation(m_vulkanRenderDevice.getVmaAllocator(), vulkanBuffer.vmaAllocation,offset,size);
			}

		}
		else
		{


			assert(false && "Transfer Manager does not handle non host visible memory for now");

			/*
			size_t offset{ 0 };
			bool result = allocateInstagingBuffer(offset,size);

			if (result)
			{

			}
			else
			{

			}
			*/

			//allocate from staging buffer
			//Copy to staging buffer 
			//post job

			//copy to temp cpu side buffer

		}


	}



	void VulkanTransferManager::upload(std::byte*, const size_t size, const TextureHandle targetTexture)
	{

		assert(false && "need to implement");

	}

}