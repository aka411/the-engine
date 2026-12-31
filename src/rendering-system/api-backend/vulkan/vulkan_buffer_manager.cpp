#include <volk.h>
#include <vk_mem_alloc.h>

#include <the-engine/rendering-system/api-backend/vulkan/vulkan_buffer_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/rendering-system/types/buffer.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{
	static VkBufferUsageFlags getVkBufferUsageFlagBits(const BufferUsage bufferUsage)
	{
		VkBufferUsageFlags flags{ 0 };

		if (bufferUsage.hasBit( BufferUsageBit::TRANSFER_SRC_BIT))    flags |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::TRANSFER_DST_BIT))    flags |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::UNIFORM_BUFFER_BIT))  flags |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::STORAGE_BUFFER_BIT))  flags |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::VERTEX_BUFFER_BIT))   flags |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::INDEX_BUFFER_BIT))    flags |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::INDIRECT_BUFFER_BIT)) flags |= VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
		if (bufferUsage.hasBit(BufferUsageBit::DEVICE_ADDRESS_BIT))  flags |= VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

		return flags;
	}


	static VkMemoryPropertyFlags getVkMemoryPropertyFlags(const MemoryPropertyFlags memoryPropertyFlags)
	{
		VkMemoryPropertyFlags flags{ 0 };


		if (memoryPropertyFlags.hasBit(MemoryPropertyBit::DEVICE_LOCAL_BIT)) flags |= VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
	
		if (memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_VISIBLE_BIT)) flags |= VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
			
		if (memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_COHERENT_BIT)) flags |= VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
	
		if (memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_CACHED_BIT))	flags |= VK_MEMORY_PROPERTY_HOST_CACHED_BIT;


		return flags;
	}

	static VmaAllocationCreateFlags getVmaAllocationCreateFlags(const MemoryPropertyFlags memoryPropertyFlags)
	{
		VmaAllocationCreateFlags flags{ 0 };


		if (memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_VISIBLE_BIT))
		{
			flags |= VMA_ALLOCATION_CREATE_MAPPED_BIT;

			if (memoryPropertyFlags.hasBit(MemoryPropertyBit::HOST_CACHED_BIT))
			{
				flags |= VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT;
			}
			else
			{
				flags |= VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
			}
		}

		if (memoryPropertyFlags.hasBit(MemoryPropertyBit::DEVICE_LOCAL_BIT))
		{
			//flags |= ;
		}



		return flags;
	}


	static VmaAllocationCreateInfo getVmaAllocationCreateInfo(const MemoryPropertyFlags& memoryPropertyFlags)
	{
		VmaAllocationCreateInfo vmaAllocationCreateInfo{};

		vmaAllocationCreateInfo.flags = getVmaAllocationCreateFlags(memoryPropertyFlags);
		//vmaAllocationCreateInfo.memoryTypeBits = ; 
		//vmaAllocationCreateInfo.pool;
		//vmaAllocationCreateInfo.preferredFlags;
		//vmaAllocationCreateInfo.priority;
		//vmaAllocationCreateInfo.pUserData;
		//vmaAllocationCreateInfo.requiredFlags;

		vmaAllocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO;


		return vmaAllocationCreateInfo;
	}






	VulkanBufferManager::VulkanBufferManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice)
	{

	}


	VulkanBufferManager::~VulkanBufferManager()
	{
		VmaAllocator& allocator = m_vulkanRenderDevice.getVmaAllocator();

		assert(false && "TODO:");
/*
		for (const auto& bufferInfo : m_vulkanBuffers)
		{
			if (bufferInfo.vkBuffer != VK_NULL_HANDLE)
			{
				vmaDestroyBuffer(allocator, bufferInfo.vkBuffer, bufferInfo.vmaAllocation);
			}
		}
		*/
	}



	const BufferHandle VulkanBufferManager::createBuffer(const BufferCreateInfo& bufferCreateInfo)
	{


		VkBufferCreateInfo vkBufferInfo{};
		vkBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		vkBufferInfo.size = bufferCreateInfo.size;
		vkBufferInfo.usage = getVkBufferUsageFlagBits(bufferCreateInfo.bufferUsage);
		vkBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;// VK_SHARING_MODE_CONCURRENT;//Headache


		
		VmaAllocationCreateInfo vmaAllocInfo = getVmaAllocationCreateInfo(bufferCreateInfo.memoryPropertyFlags);

		VkBuffer buffer{};
		VmaAllocation allocation{};
		VmaAllocationInfo allocationResult{};

		/*
		VkPhysicalDeviceMemoryProperties vkPhysicalDeviceMemoryProperties{};
		vkGetPhysicalDeviceMemoryProperties(m_vulkanRenderDevice.getVkPhysicalDevice(), &vkPhysicalDeviceMemoryProperties);
		std::vector<VmaBudget> budgets(vkPhysicalDeviceMemoryProperties.memoryHeapCount);
		vmaGetHeapBudgets(m_vulkanRenderDevice.getVmaAllocator(), budgets.data());
		*/

		VkResult result = vmaCreateBuffer(
			m_vulkanRenderDevice.getVmaAllocator(),
			&vkBufferInfo,
			&vmaAllocInfo,
			&buffer,
			&allocation,
			&allocationResult
		);

		if (result != VK_SUCCESS) 
		{ 
			assert(false && "VulkanBackend : Buffer Allocation failed");
		}

	

		VulkanBuffer vulkanBuffer{};
	
		if (vmaAllocInfo.flags & VMA_ALLOCATION_CREATE_MAPPED_BIT)
		{
			vulkanBuffer.isMapped = true;
			vulkanBuffer.ptr = allocationResult.pMappedData;
		}


		vulkanBuffer.vkBuffer = buffer;
		vulkanBuffer.vmaAllocation = allocation;

	
		vulkanBuffer.bufferCreateInfo = bufferCreateInfo;

		BufferHandle bufferHandle{};
		bufferHandle.id = m_vulkanBuffers.addItem(vulkanBuffer);

		return bufferHandle;
	}


	const VulkanBuffer VulkanBufferManager::getVulkanBuffer(const BufferHandle& bufferHandle) const
	{

		assert(bufferHandle.id <= m_vulkanBuffers.size() && "VulkanBufferManager : Invalid BufferHandle");

		return m_vulkanBuffers[bufferHandle.id];
	}


	void VulkanBufferManager::destroyBuffer(const BufferHandle& bufferHandle)
	{
		if (bufferHandle.id == 0 || bufferHandle.id > m_vulkanBuffers.size())
		{
			return;
		}

		const size_t index = bufferHandle.id;
		auto& internalInfo = m_vulkanBuffers[index];

		if (internalInfo.vkBuffer != VK_NULL_HANDLE)
		{
			vmaDestroyBuffer(
				m_vulkanRenderDevice.getVmaAllocator(),
				internalInfo.vkBuffer,
				internalInfo.vmaAllocation
			);


			m_vulkanBuffers.remove(index);
	

		}
	}


}