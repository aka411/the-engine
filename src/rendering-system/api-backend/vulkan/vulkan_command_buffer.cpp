#include <cassert>

#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer.h>

#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/rhi/framebuffer.h>

#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_framebuffer_helper.h>
#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_image_barrier_helpers.h>

#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_buffer_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_texture_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_presentation_system.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_pipeline_manager.h>

#include <the-engine/rendering-system/api-backend/vulkan/types/vulkan_profile_limits.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{






	VulkanCommandBuffer::VulkanCommandBuffer(VulkanRenderDevice& vulkanRenderDevice, VkCommandBuffer vkCommandBuffer, uint32_t vulkanQueueFamilyIndex,
		VkQueue vulkanTargetQueue) :
		ICommandBuffer(RenderingAPI::VULKAN_1_3),
		m_vulkanRenderDevice(vulkanRenderDevice),
		m_vulkanQueueFamilyIndex(vulkanQueueFamilyIndex),
		m_vulkanTargetQueue(vulkanTargetQueue),
		m_vkCommandBuffer(vkCommandBuffer)
	{



	}


	VulkanCommandBuffer::~VulkanCommandBuffer()
	{


	}


	// Recording Control
	void VulkanCommandBuffer::beginCommandBuffer()
	{
		vkResetCommandBuffer(m_vkCommandBuffer, 0);


		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;


		if (vkBeginCommandBuffer(m_vkCommandBuffer, &beginInfo) != VK_SUCCESS)
		{
			assert(false && "failed to begin recording command buffer!");
		}

		m_isRecording = true;

	}

	void VulkanCommandBuffer::beginRendering(const Framebuffer& framebuffer)
	{
		VulkanRenderingInfo vulkanRenderingInfo{};
		toVulkanRenderingInfo(vulkanRenderingInfo, framebuffer, m_vulkanRenderDevice.getVulkanTextureManager(), m_vulkanRenderDevice.getVulkanPresentationSystem().getVkSwapchainImageView());

		vkCmdBeginRendering(m_vkCommandBuffer, &vulkanRenderingInfo.vkRenderingInfo);
	}

	void VulkanCommandBuffer::endRendering()
	{
		vkCmdEndRendering(m_vkCommandBuffer);
	}


	void VulkanCommandBuffer::endCommandBuffer()
	{
		if (vkEndCommandBuffer(m_vkCommandBuffer) != VK_SUCCESS)
		{
			assert(false && "failed to record command buffer!");
		}
		m_isRecording = false;
	}


	void VulkanCommandBuffer::reset()
	{
		vkResetCommandBuffer(m_vkCommandBuffer, 0);
	}


	// Pipeline & State
	void VulkanCommandBuffer::bindPipeline(const PipelineHandle& pipelineHandle)
	{
		
		m_vulkanPipelineObject = m_vulkanRenderDevice.getVulkanPipelineManager().getVulkanPipelineObject(pipelineHandle);

		vkCmdBindPipeline(m_vkCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_vulkanPipelineObject.vkPipeline);

		//vkCmdBindDescriptorSets(m_vkCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_vulkanPipelineObject.vkPipelineLayout,0,1,set,0,nullptr);

		//m_vulkanDescriptorSetState = VulkanDescriptorSetState(m_vkCommandBuffer, m_vulkanPipelineObject.m_vkPipelineLayout, m_vulkanResourceResolver.getBindlessImageVkDescriptorSet(), m_vulkanPipelineObject.m_vkDescriptorSetLayouts, m_vulkanDescriptorSetManager);


	}


	void VulkanCommandBuffer::setViewPort(const float x, const float y, const float width, const float height)
	{

		VkViewport viewport{};
		viewport.x = x;
		viewport.y = y;
		viewport.width = width;
		viewport.height = height;
		viewport.minDepth = 0.0f;
		viewport.maxDepth = 1.0f;

		vkCmdSetViewport(m_vkCommandBuffer, 0, 1, &viewport);

	}

	void VulkanCommandBuffer::setScissor(const int32_t x, const int32_t y, const uint32_t width, const uint32_t height)
	{
		VkRect2D scissor{};
		scissor.offset = { x, y };
		scissor.extent = { width ,height };
		vkCmdSetScissor(m_vkCommandBuffer, 0, 1, &scissor);
	}

	// Resource Binding
	void VulkanCommandBuffer::bindBindlessDescriptorSet()
	{
		vkCmdBindDescriptorSets(m_vkCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,m_vulkanPipelineObject.vkPipelineLayout,0,1,&m_vulkanRenderDevice.getVulkanDescriptorSetManager().getBindlessImageVkDescriptorSet(),0,nullptr);
	}


	void VulkanCommandBuffer::bindUniformBuffer(uint32_t set, uint32_t binding, const BufferHandle& bufferHandle, uint64_t offset, uint64_t range)
	{
		const auto& VulkanBuffer = m_vulkanRenderDevice.getVulkanBufferManager().getVulkanBuffer(bufferHandle);

		VkDescriptorBufferInfo bufferInfo{};
		bufferInfo.buffer = VulkanBuffer.vkBuffer;
		bufferInfo.offset = offset;
		bufferInfo.range = range;

		assert(false && "Not Implemented");
		//m_vulkanDescriptorSetState.bindBuffer(set, binding, bufferInfo, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER);

	}

	void VulkanCommandBuffer::bindStorageBuffer(uint32_t set, uint32_t binding, const BufferHandle& bufferHandle, uint64_t offset, uint64_t range)
	{
		const auto& VulkanBuffer = m_vulkanRenderDevice.getVulkanBufferManager().getVulkanBuffer(bufferHandle);

		VkDescriptorBufferInfo bufferInfo{};
		bufferInfo.buffer = VulkanBuffer.vkBuffer;
		bufferInfo.offset = offset;
		bufferInfo.range = range;

		assert(false && "Not Implemented");
		//m_vulkanDescriptorSetState.bindBuffer(set, binding, bufferInfo, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER);
	}

	void VulkanCommandBuffer::bindVertexBuffer(int bindingPoint, const BufferHandle& bufferHandle)
	{
		const auto& vulkanBuffer = m_vulkanRenderDevice.getVulkanBufferManager().getVulkanBuffer(bufferHandle);
		VkBuffer vertexBuffers[] = { vulkanBuffer.vkBuffer };
		VkDeviceSize offsets[] = { 0 };

		vkCmdBindVertexBuffers(
			m_vkCommandBuffer,
			bindingPoint,              // firstBinding
			1,              // bindingCount
			vertexBuffers,
			offsets
		);
	}

	void  VulkanCommandBuffer::bindIndexBuffer(const BufferHandle& bufferHandle)
	{

		const auto& vulkanBuffer = m_vulkanRenderDevice.getVulkanBufferManager().getVulkanBuffer(bufferHandle);

		vkCmdBindIndexBuffer(
			m_vkCommandBuffer,
			vulkanBuffer.vkBuffer,
			0,                        // offset
			VK_INDEX_TYPE_UINT32      // indexType //Dont hardcode?
		);
	}


	void  VulkanCommandBuffer::setPushConstants(const void* data, uint32_t size)
	{
		assert(size <= PUSH_CONSTANT_MAX_SIZE && "Push Constant limit is 128 bytes");

		vkCmdPushConstants(
			m_vkCommandBuffer,
			m_vulkanPipelineObject.vkPipelineLayout,
			m_vulkanPipelineObject.pushConstantShaderStageFlags,
			PUSH_CONSTANT_ABSOLUTE_OFFSET,
			PUSH_CONSTANT_MAX_SIZE,
			data
		);

	}


	void VulkanCommandBuffer::insertImageBarrier(const TextureHandle texturehandle, const TextureLayout srcLayout, const TextureLayout dstLayout)
	{



		// Retrieve the actual Vulkan texture object
		const auto& vulkanTexture = m_vulkanRenderDevice.getVulkanTextureManager().getVulkanTexture(texturehandle);

		auto& src = getBarrier(srcLayout);
		auto& dst = getBarrier(dstLayout);


		VkImageMemoryBarrier2 barrier{};
		barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
		barrier.pNext = nullptr;

		// Source state
		barrier.srcStageMask = src.stageMask;
		barrier.srcAccessMask = src.accessMask;
		barrier.oldLayout = src.layout;

		// Destination state
		barrier.dstStageMask = dst.stageMask;
		barrier.dstAccessMask = dst.accessMask;
		barrier.newLayout = dst.layout;


		barrier.image = vulkanTexture.vkImage;


		VkImageAspectFlags aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		if (isDepthFormat(vulkanTexture.createinfo.desc.format))
		{
			aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;


			if (hasStencilComponent(vulkanTexture.createinfo.desc.format))
			{
				aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
			}
		}

		barrier.subresourceRange.aspectMask = aspectMask;
		barrier.subresourceRange.baseMipLevel = 0;
		barrier.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
		barrier.subresourceRange.baseArrayLayer = 0;
		barrier.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;

		//Queue family ownership transfer (For MVP we are using UNIFIED Queue)
		barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;


		VkDependencyInfo dependencyInfo{};
		dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dependencyInfo.imageMemoryBarrierCount = 1;
		dependencyInfo.pImageMemoryBarriers = &barrier;


		vkCmdPipelineBarrier2(m_vkCommandBuffer, &dependencyInfo);
		
	}

	void VulkanCommandBuffer::insertImageBarrierForSwapChainImage(const TextureLayout srcLayout, const TextureLayout dstLayout)
	{
		insertImageBarrier(m_vulkanRenderDevice.getVulkanPresentationSystem().getVkSwapchainImage(), m_vulkanRenderDevice.getVulkanPresentationSystem().getVkSwapchainImageView(), srcLayout, dstLayout);
	}

	void VulkanCommandBuffer::insertImageBarrier(VkImage vkImage, VkImageView vkImageView, const TextureLayout srcLayout, const TextureLayout dstLayout)
	{

		auto& src = getBarrier(srcLayout);
		auto& dst = getBarrier(dstLayout);

		VkImageMemoryBarrier2 barrier{};
		barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
		barrier.pNext = nullptr;

		// Source state
		barrier.srcStageMask = src.stageMask;
		barrier.srcAccessMask = src.accessMask;
		barrier.oldLayout = src.layout;

		// Destination state
		barrier.dstStageMask = dst.stageMask;
		barrier.dstAccessMask = dst.accessMask;
		barrier.newLayout = dst.layout;


		barrier.image = vkImage;


		VkImageAspectFlags aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		/*
		if (isDepthFormat(vulkanTexture.createinfo.desc.format))
		{
			aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;


			if (hasStencilComponent(vulkanTexture.createinfo.desc.format))
			{
				aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
			}
		}
		*/

		barrier.subresourceRange.aspectMask = aspectMask;
		barrier.subresourceRange.baseMipLevel = 0;
		barrier.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
		barrier.subresourceRange.baseArrayLayer = 0;
		barrier.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;

		//Queue family ownership transfer (For MVP we are using UNIFIED Queue)
		barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;


		VkDependencyInfo dependencyInfo{};
		dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dependencyInfo.imageMemoryBarrierCount = 1;
		dependencyInfo.pImageMemoryBarriers = &barrier;


		vkCmdPipelineBarrier2(m_vkCommandBuffer, &dependencyInfo);

	}


	//Draw Commands
	void  VulkanCommandBuffer::drawIndexed(uint32_t indexCount, uint32_t firstIndex, int32_t vertexOffset)
	{


		vkCmdDrawIndexed(
			m_vkCommandBuffer,
			indexCount,      
			1,      // instanceCount
			firstIndex,      // firstIndex
			vertexOffset,      // vertexOffset (added to each index)
			0       // firstInstance
		);


	}

	void  VulkanCommandBuffer::draw(uint32_t vertexCount, uint32_t firstVertex)
	{

		vkCmdDraw(
			m_vkCommandBuffer,
			vertexCount,      
			1,      // instanceCount
			firstVertex,     
			0       // firstInstance
		);
	}


	
	//Native Methods
	VkCommandBuffer& VulkanCommandBuffer::getVkCommandBuffer()
	{
		return m_vkCommandBuffer;
	}

	uint32_t VulkanCommandBuffer::getVulkanQueueFamilyIndex() const
	{
		return m_vulkanQueueFamilyIndex;
	}

	VkQueue VulkanCommandBuffer::getVulkanTargetQueue() const
	{
		return m_vulkanTargetQueue;
	}
	

}