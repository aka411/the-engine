#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <VkBootstrap.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{

	VkQueueFlags VulkanCommandBufferManager::toVkQueueFlags(const VulkanQueueCapability& vulkanQueueCapability) const
	{

		VkQueueFlags vkQueueFlags{};

		if (vulkanQueueCapability.hasQueueCapability(QueueCapability::GRAPHICS)) vkQueueFlags |= VK_QUEUE_GRAPHICS_BIT;
		if (vulkanQueueCapability.hasQueueCapability(QueueCapability::COMPUTE)) vkQueueFlags |= VK_QUEUE_COMPUTE_BIT;
		if (vulkanQueueCapability.hasQueueCapability(QueueCapability::TRANSFER)) vkQueueFlags |= VK_QUEUE_TRANSFER_BIT;
		//if (vulkanQueueCapability.hasQueueCapability()) vkQueueFlags |= VK_QUEUE_PRESENT_BIT

		return vkQueueFlags;
	}

	void VulkanCommandBufferManager::QueryQueueFamilyFromDevice()
	{
		uint32_t queueFamilyCount = 0;
		vkGetPhysicalDeviceQueueFamilyProperties(m_vulkanRenderDevice.getVkPhysicalDevice(), &queueFamilyCount, nullptr);

		m_physcialDeviceQueueFamilies.resize(queueFamilyCount);
		vkGetPhysicalDeviceQueueFamilyProperties(m_vulkanRenderDevice.getVkPhysicalDevice(), &queueFamilyCount, m_physcialDeviceQueueFamilies.data());

	}

	const uint32_t VulkanCommandBufferManager::getQueueFamilyIndexFor(const VulkanQueueCapability& vulkanQueueCapability)
	{
		const auto& it = m_queueCapabilityToVkQueueFamilyIndex.find(vulkanQueueCapability);

		const auto vkQueueFlags = toVkQueueFlags(vulkanQueueCapability);

		if (it != m_queueCapabilityToVkQueueFamilyIndex.end())
		{
			return it->second;
		}

		for (uint32_t i = 0; i < m_physcialDeviceQueueFamilies.size();++i)
		{
			if (vkQueueFlags & m_physcialDeviceQueueFamilies[i].queueFlags)
			{
				if (vulkanQueueCapability.hasQueueCapability(QueueCapability::PRESENT))
				{
				//Disabled cause in android VkSurface is not avaliable when this check is performed
				/*
					if (!checkIfFamilyIndexSupportsPresent(i))
					{
						continue;
					}
				*/

				}

				m_queueCapabilityToVkQueueFamilyIndex.insert({ vulkanQueueCapability,i });
				return i;
			}
		}

		assert(false && "Queue Family for this requested Queue Capability doesnt exsist");

		return -1;
	}

	bool VulkanCommandBufferManager::checkIfFamilyIndexSupportsPresent(const uint32_t vkQueueFamilyIndex) const
	{
		VkBool32 presentSupport{ VK_FALSE };
		assert(m_vulkanRenderDevice.getVkSurfaceKHR() != VK_NULL_HANDLE && "VkSurfaceKHR not valid to check for present support");
		
		auto vkResult = vkGetPhysicalDeviceSurfaceSupportKHR(m_vulkanRenderDevice.getVkPhysicalDevice(), vkQueueFamilyIndex, m_vulkanRenderDevice.getVkSurfaceKHR(), &presentSupport);
		if (vkResult != VK_SUCCESS)
		{
			assert(false && "Something went wrong when calling vkGetPhysicalDeviceSurfaceSupportKHR");
		}
		return presentSupport;
	}


	VulkanCommandBufferManager::VulkanQueue VulkanCommandBufferManager::getVulkanQueue(const VulkanQueueCapability& vulkanQueueCapability)
	{

		//assert(false && "TODO");





		VulkanQueue vulkanQueue;


		const uint32_t queueFamilyIndex = getQueueFamilyIndexFor(vulkanQueueCapability);
		//const uint8_t queueIndex = m_vulkanRenderDevice.getvkbDevice();

		vulkanQueue.queueFamilyIndex = queueFamilyIndex;
		vkGetDeviceQueue(m_vulkanRenderDevice.getVkDevice(), queueFamilyIndex, 0, &vulkanQueue.vkQueue);

		
		//static_assert(false && "add checks");

		return vulkanQueue;
	}



	VulkanCommandBufferManager::VulkanCommandBufferManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice)
	{

		

	}

	void VulkanCommandBufferManager::initialize()
	{
		QueryQueueFamilyFromDevice();
	}


	VulkanCommandBufferManager::~VulkanCommandBufferManager()
	{
		assert(false && "TODO");

		/*
		for (;;)
		{
			vkDestroyCommandPool(m_vulkanRenderDevice.getVkDevice(), , nullptr);
		}
		*/
	}


	VulkanCommandBufferManager::VulkanCommandBufferObject VulkanCommandBufferManager::createVkCommandBuffer(
		const VulkanCommandBufferPoolType& vulkanCommandBufferPoolType,
		const VulkanQueueCapability& vulkanQueueCapability)
	{



		assert(VulkanCommandBufferPoolType::RESETTABLE == vulkanCommandBufferPoolType && " Only supports resetable for now");

		//m_resetableCommandBufferPools.
		if (m_resetableCommandBufferPools.find(vulkanQueueCapability) == m_resetableCommandBufferPools.end())
		{


			VkCommandPoolCreateInfo commandPoolInfo = {};
			commandPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
			commandPoolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
			commandPoolInfo.queueFamilyIndex = getVulkanQueue(vulkanQueueCapability).queueFamilyIndex;
			commandPoolInfo.pNext = nullptr;

			VkCommandPool vkCommandPool;

			if ((vkCreateCommandPool(m_vulkanRenderDevice.getVkDevice(), &commandPoolInfo, nullptr, &vkCommandPool) != VK_SUCCESS))
			{
				assert(false && "Failed to create command pool");
			}


			m_resetableCommandBufferPools[vulkanQueueCapability] = vkCommandPool;

		}


		VkCommandPool& vkCommandPool = m_resetableCommandBufferPools.at(vulkanQueueCapability);

		VkCommandBufferAllocateInfo commandBufferAllocInfo = {};
		commandBufferAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		commandBufferAllocInfo.commandBufferCount = 1;
		commandBufferAllocInfo.commandPool = vkCommandPool;
		commandBufferAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		commandBufferAllocInfo.pNext = nullptr;


		VkCommandBuffer vkCommandBuffer{};

		if ((vkAllocateCommandBuffers(m_vulkanRenderDevice.getVkDevice(), &commandBufferAllocInfo, &vkCommandBuffer) != VK_SUCCESS))
		{
			assert(false && "Failed to allocate command buffers");
		}

		VulkanCommandBufferObject vulkanCommandBufferObject;
		vulkanCommandBufferObject.vulkanQueue = getVulkanQueue(vulkanQueueCapability);
		vulkanCommandBufferObject.vkCommandBuffer = vkCommandBuffer;
		return vulkanCommandBufferObject;

	}


	VkResult VulkanCommandBufferManager::submitVulkanCommandBuffer(VulkanCommandBuffer& vulkanCommandBuffer, VkSubmitInfo& vkSubmitInfo, VkFence& vkFence)
	{
		assert(false && "TODO : failure means something went wrong upstream when creating command buffer");
		auto& mutex = m_queueMap.at(vulkanCommandBuffer.getVulkanTargetQueue());

		std::lock_guard guard(mutex);

		return vkQueueSubmit(vulkanCommandBuffer.getVulkanTargetQueue(), 1, &vkSubmitInfo, vkFence);
	}

}