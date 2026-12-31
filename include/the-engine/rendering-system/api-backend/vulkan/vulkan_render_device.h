#pragma once
#include <the-engine/rendering-system/rhi/i_render_device.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer_manager.h>

#include <VkBootstrap.h>
#include <vk_mem_alloc.h>


#include <bitset>
#include <cassert>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_descriptor_set_manager.h>


namespace TheEngine::Platform
{
    class IVulkanSurfaceCreator;
}


namespace TheEngine::RenderingSystem::VulkanBackend
{



    class VulkanCommandBuffer;
    class VulkanTextureManager;
    class VulkanBufferManager;
    class VulkanPipelineManager;
    class VulkanTransferManager;
    class VulkanShaderManager;
    class VulkanPresentationSystem;
    class VulkanRenderDevice final : public IRenderDevice
    {

    private:

        vkb::PhysicalDevice m_vkbPhysicalDevice{};
        vkb::Instance m_vkbInstance{};
        vkb::Device m_vkbDevice{};

        VmaAllocator m_vmaAllocator{};

        TheEngine::Platform::IVulkanSurfaceCreator& m_vulkanSurfaceCreator;
        VkSurfaceKHR m_vkSurfaceKHR{VK_NULL_HANDLE};
        bool m_recreateVkSurfaceKHR{ false };
   

        VulkanDescriptorSetManager m_vulkanDescriptorSetManager;
        VulkanCommandBufferManager m_vulkanCommandBufferManager;


     

        vkb::Device createVKBLogicalDevice(vkb::PhysicalDevice& vkbPhysicalDevice) const;
        inline VmaAllocator createVmaAllocator(const VkInstance& vkInstance, const VkPhysicalDevice& vkPhysicalDevice, const VkDevice& vkDevice) const;

        void initializeSubsystems();
        

    public:

        VulkanRenderDevice(TheEngine::Platform::IVulkanSurfaceCreator& vulkanSurfaceCreator,vkb::Instance& vkbInstance, VkSurfaceKHR& vkSurfaceKHR);
        VulkanRenderDevice(TheEngine::Platform::IVulkanSurfaceCreator& vulkanSurfaceCreator,vkb::Instance& vkbInstance);

        ~VulkanRenderDevice();



        VulkanCommandBuffer createVulkanCommandBuffer(
            const VulkanCommandBufferPoolType& commandBufferPoolType,
            const VulkanQueueCapability& vulkanQueueCapability);

        //Blocking call
        VkResult submitVulkanCommandBuffer(VulkanCommandBuffer& vulkanCommandBuffer, VkSubmitInfo& vkSubmitInfo, VkFence& vkFence);


        //  Subsystems

        VulkanBufferManager& getVulkanBufferManager();
        VulkanTextureManager& getVulkanTextureManager();
        VulkanShaderManager& getVulkanShaderManager();
        VulkanTransferManager& getVulkanTransferManager();
        VulkanPipelineManager& getVulkanPipelineManager();

        VulkanDescriptorSetManager& getVulkanDescriptorSetManager();

        VulkanPresentationSystem& getVulkanPresentationSystem();



        //Need to keep track and delete
        VkFence createVkFence(const bool signaled);
        VkSemaphore createVkSemaphore();



        VkSurfaceKHR getVkSurfaceKHR();
        VkSurfaceKHR createVkSurfaceKHR();
        void setRecreateVkSurfaceKHR(bool recreateVkSurfaceKHR);
        bool recreateVkSurfaceKHR() const;

        virtual void waitTillGPUIdle() override;




        //Getters
        vkb::PhysicalDevice& getvkbPhysicalDevice();
        vkb::Device& getvkbDevice();

        VkInstance getVkInstance();
        VkPhysicalDevice& getVkPhysicalDevice();
        VkDevice& getVkDevice();
        VmaAllocator& getVmaAllocator();

    };

}