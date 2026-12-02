#pragma once
#include <map>

#include <volk.h>

#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer.h>
#include <cassert>

#include <bitset>
#include <mutex>
#include <vector>

#include <compare>
#include <cstdint>

namespace TheEngine::RenderingSystem::VulkanBackend
{

	enum class VulkanCommandBufferPoolType
	{
		TRANSIENT,
		RESETTABLE
	};

    enum class QueueCapability : uint8_t
    {
        GRAPHICS ,
        TRANSFER ,
        COMPUTE ,
        PRESENT 

    };
    class VulkanQueueCapability
    {
    private:

        uint8_t m_queueCapability{ 0 };

    public:

        VulkanQueueCapability() = default;

        auto operator<=>(const VulkanQueueCapability&) const = default;
        bool operator==(const VulkanQueueCapability&) const = default;

        VulkanQueueCapability& set(const QueueCapability queueCapability)
        {
            m_queueCapability |= static_cast<uint8_t>(queueCapability);

            return *this;
        }

        void setUnifiedQueue()
        {
            this->set(QueueCapability::GRAPHICS)
                .set(QueueCapability::COMPUTE)
                .set(QueueCapability::TRANSFER)
                .set(QueueCapability::PRESENT);
        }

        bool hasQueueCapability(const QueueCapability& queueCapability) const 
        {
            return m_queueCapability & static_cast<uint8_t>(queueCapability);
        };
        const std::bitset<4> getMask() const { return m_queueCapability; }
    };


	class VulkanRenderDevice;
	class VulkanCommandBufferManager
	{

	private :

		VulkanRenderDevice& m_vulkanRenderDevice;

        //map to queue family index
		std::map<VulkanQueueCapability, VkCommandPool > m_resetableCommandBufferPools;

        //A queue to mutex map
        std::map<VulkanQueueCapability, uint32_t > m_queueCapabilityToVkQueueFamilyIndex;
        std::map<VkQueue, std::mutex> m_queueMap;
        // std::map < VkQueueFamilyIndex,
         //QueueFamily n ----> queues m

        VkQueueFlags toVkQueueFlags(const VulkanQueueCapability& vulkanQueueCapability) const;

        std::vector<VkQueueFamilyProperties> m_physcialDeviceQueueFamilies;
        void QueryQueueFamilyFromDevice();
        const uint32_t getQueueFamilyIndexFor(const VulkanQueueCapability& vulkanQueueCapability);
   
        bool checkIfFamilyIndexSupportsPresent(const uint32_t vkQueueFamilyIndex) const;
        struct VulkanQueue
        {
            VkQueue vkQueue{ VK_NULL_HANDLE };
            int8_t queueFamilyIndex{ -1 };
            int8_t queueIndex{ -1 };
        };
        VulkanQueue getVulkanQueue(const VulkanQueueCapability& vulkanQueueCapability);



	public :

		VulkanCommandBufferManager(VulkanRenderDevice& vulkanRenderDevice);
        void initialize();
		~VulkanCommandBufferManager();

        struct VulkanCommandBufferObject
        {
            VulkanQueue vulkanQueue{};
            VkCommandBuffer vkCommandBuffer{};
        };
        VulkanCommandBufferObject createVkCommandBuffer(
			const VulkanCommandBufferPoolType& vulkanCommandBufferPoolType,
			const VulkanQueueCapability& vulkanQueueCapability);



        VkResult submitVulkanCommandBuffer(VulkanCommandBuffer& vulkanCommandBuffer, VkSubmitInfo& vkSubmitInfo, VkFence& vkFence);

	};


}