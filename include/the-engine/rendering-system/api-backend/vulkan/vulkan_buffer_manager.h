#pragma once
#include <the-engine/rendering-system/rhi/i_buffer_manager.h>


#include <volk.h>
#include <vk_mem_alloc.h>
#include <the-engine/utils/slot_vector.h>
#include <the-engine/rendering-system/types/buffer.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{
	class VulkanRenderDevice;
	

	struct VulkanBuffer
	{
		VkBuffer vkBuffer{ VK_NULL_HANDLE };
		VmaAllocation vmaAllocation{ nullptr };
		BufferCreateInfo bufferCreateInfo{};

		void* ptr{ nullptr };
		bool isMapped{ false };
	};


	class VulkanBufferManager final : public IBufferManager
	{

	private :
		VulkanRenderDevice& m_vulkanRenderDevice;

		SlotVector<VulkanBuffer> m_vulkanBuffers;
	
	public :
	
		VulkanBufferManager(VulkanRenderDevice& vulkanRenderDevice);
		~VulkanBufferManager();

		const BufferHandle createBuffer(const BufferCreateInfo& bufferCreateInfo) override;

		const VulkanBuffer getVulkanBuffer(const BufferHandle& bufferHandle) const;

		void destroyBuffer(const BufferHandle& bufferHandle) override;

	};






}