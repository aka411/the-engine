#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>

#include <iostream>



#include <the-engine/rendering-system/api-backend/vulkan/vulkan_presentation_system.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_command_buffer.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_buffer_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_texture_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_shader_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_pipeline_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_transfer_manager.h>

#include <the-engine/platform/backend/i_vulkan_surface_creator.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{




	inline vkb::Device VulkanRenderDevice::createVKBLogicalDevice(vkb::PhysicalDevice& vkbPhysicalDevice) const
	{


		vkb::DeviceBuilder deviceBuilder{ vkbPhysicalDevice };

		VkPhysicalDeviceBufferDeviceAddressFeatures bufferDeviceAddressFeatures{};
		bufferDeviceAddressFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES;
		bufferDeviceAddressFeatures.bufferDeviceAddress = VK_TRUE;
		//bufferDeviceAddressFeatures.bufferDeviceAddressCaptureReplay = VK_TRUE; //NOTE: Enable later when debugging

		//Disabled for now
		//VkPhysicalDeviceScalarBlockLayoutFeatures scalarBlockLayoutFeatures = {};
		//scalarBlockLayoutFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES;
		//scalarBlockLayoutFeatures.scalarBlockLayout = VK_TRUE;

		VkPhysicalDeviceDynamicRenderingFeatures dynamicRenderingFeatures{};
		dynamicRenderingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;
		dynamicRenderingFeatures.dynamicRendering = VK_TRUE;

		VkPhysicalDeviceSynchronization2Features sync2Features{};
		sync2Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES;
		sync2Features.synchronization2 = VK_TRUE;

	
		VkPhysicalDeviceDescriptorIndexingFeatures indexingFeatures{};
		indexingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;


		indexingFeatures.descriptorBindingSampledImageUpdateAfterBind = VK_TRUE;
		indexingFeatures.descriptorBindingPartiallyBound = VK_TRUE;
		indexingFeatures.descriptorBindingVariableDescriptorCount = VK_TRUE;

		indexingFeatures.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
		indexingFeatures.shaderStorageBufferArrayNonUniformIndexing = VK_TRUE;
		indexingFeatures.runtimeDescriptorArray = VK_TRUE;
	

		auto logicalDeviceResult = deviceBuilder
			.add_pNext(&dynamicRenderingFeatures)
			.add_pNext(&bufferDeviceAddressFeatures)
			//.add_pNext(&scalarBlockLayoutFeatures)
			.add_pNext(&indexingFeatures)
			.add_pNext(&sync2Features)
			.build();

		if (!logicalDeviceResult)
		{
			//TODO
			assert(false && ("Failed to create logical device : " + logicalDeviceResult.error().message()).c_str());
	
		}


		vkb::Device vkbDevice = logicalDeviceResult.value();

		return vkbDevice;
	}

	inline VmaAllocator VulkanRenderDevice::createVmaAllocator(const VkInstance& vkInstance, const VkPhysicalDevice& vkPhysicalDevice, const VkDevice& vkDevice) const
	{
	

		VmaAllocatorCreateInfo allocatorCreateInfo = {};
		allocatorCreateInfo.flags = VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT | VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;

		allocatorCreateInfo.vulkanApiVersion = VK_API_VERSION_1_3;

		allocatorCreateInfo.instance = vkInstance;
		allocatorCreateInfo.physicalDevice = vkPhysicalDevice;
		allocatorCreateInfo.device = vkDevice;




		VmaVulkanFunctions vmaVulkanFunctions{};
		vmaImportVulkanFunctionsFromVolk(&allocatorCreateInfo, &vmaVulkanFunctions);

		allocatorCreateInfo.pVulkanFunctions = &vmaVulkanFunctions;

		VmaAllocator vmaAllocator{};

		auto allocatorCreateResult = vmaCreateAllocator(&allocatorCreateInfo, &vmaAllocator);

		if (allocatorCreateResult != VK_SUCCESS)
		{
			assert(false && "Failed to create VMA allocator");
		}
		return vmaAllocator;
	}


	void VulkanRenderDevice::initializeSubsystems()
	{

		m_vulkanDescriptorSetManager.initialize();
		m_vulkanCommandBufferManager.initialize();

		m_bufferManager = std::make_unique<VulkanBufferManager>(*this);
		m_shaderManager = std::make_unique<VulkanShaderManager>(*this);//order matters, before m_pipelineManager
		m_pipelineManager = std::make_unique<VulkanPipelineManager>(*this);
		m_transferManager = std::make_unique<VulkanTransferManager>(*this);

		m_textureManager = std::make_unique<VulkanTextureManager>(*this);
		m_presentationSystem = std::make_unique<VulkanPresentationSystem>(*this);

	}




	VulkanRenderDevice::VulkanRenderDevice(TheEngine::Platform::IVulkanSurfaceCreator& vulkanSurfaceCreator, vkb::Instance& instance, VkSurfaceKHR& vkSurfaceKHR) :
		IRenderDevice(RenderingAPI::VULKAN_1_3),
		m_vulkanSurfaceCreator(vulkanSurfaceCreator),
		m_vkbInstance(instance),
		m_vkSurfaceKHR(vkSurfaceKHR),
		m_vulkanDescriptorSetManager(*this),
		m_vulkanCommandBufferManager(*this)
	{
	



		vkb::PhysicalDeviceSelector physicalDeviceSelector{ instance, vkSurfaceKHR };



		physicalDeviceSelector.set_minimum_version(1, 3);
		physicalDeviceSelector.prefer_gpu_device_type(vkb::PreferredDeviceType::discrete);
		physicalDeviceSelector.allow_any_gpu_device_type(true);
		physicalDeviceSelector.require_present(true);


		physicalDeviceSelector.add_required_extension(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
		//physicalDeviceSelector.add_required_extension(VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME);
		//physicalDeviceSelector.add_required_extension(VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME);
		physicalDeviceSelector.add_required_extension(VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME);


		auto physicalDeviceSelectionResult = physicalDeviceSelector.select();
		if (!physicalDeviceSelectionResult)
		{
			std::string errorMessage = "Failed to select physical device: ";
			errorMessage += physicalDeviceSelectionResult.error().message();

			std::cout << errorMessage.c_str() << "\n";

			assert(false && errorMessage.c_str());
			return;
		}











		m_vkbPhysicalDevice = physicalDeviceSelectionResult.value();


		//Logical Device
		m_vkbDevice = createVKBLogicalDevice(m_vkbPhysicalDevice);



		volkLoadDevice(m_vkbDevice.device);


		// VMA allocator creation

		m_vmaAllocator = createVmaAllocator(m_vkbInstance,m_vkbPhysicalDevice,m_vkbDevice);

		initializeSubsystems();

	}



	VulkanRenderDevice::VulkanRenderDevice(TheEngine::Platform::IVulkanSurfaceCreator& vulkanSurfaceCreator, vkb::Instance& instance) :
		IRenderDevice(RenderingAPI::VULKAN_1_3),
		m_vulkanSurfaceCreator(vulkanSurfaceCreator),
		m_vkbInstance(instance),
		m_vulkanDescriptorSetManager(*this),
		m_vulkanCommandBufferManager(*this)
	{



		vkb::PhysicalDeviceSelector physicalDeviceSelector{ instance };

		physicalDeviceSelector.set_minimum_version(1, 3);
		physicalDeviceSelector.prefer_gpu_device_type(vkb::PreferredDeviceType::discrete);
		physicalDeviceSelector.allow_any_gpu_device_type(true);
		physicalDeviceSelector.require_present(true);


		physicalDeviceSelector.add_required_extension(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
		//physicalDeviceSelector.add_required_extension(VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME);
		//physicalDeviceSelector.add_required_extension(VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME);
		physicalDeviceSelector.add_required_extension(VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME);

		physicalDeviceSelector.defer_surface_initialization();// Or else will fail cause we set require_present

		auto physicalDeviceSelectionResult = physicalDeviceSelector.select();
		if (!physicalDeviceSelectionResult)
		{
			std::string errorMessage = "Failed to select physical device: ";
			errorMessage += physicalDeviceSelectionResult.error().message();

			std::cout << errorMessage.c_str() << "\n";

			assert(false && errorMessage.c_str());
			return;
		}


		m_vkbPhysicalDevice = physicalDeviceSelectionResult.value();


		//Logical Device
		m_vkbDevice = createVKBLogicalDevice(m_vkbPhysicalDevice);



		volkLoadDevice(m_vkbDevice.device);


		// VMA allocator creation

		m_vmaAllocator = createVmaAllocator(m_vkbInstance, m_vkbPhysicalDevice, m_vkbDevice);

		initializeSubsystems();


	}






	VulkanRenderDevice::~VulkanRenderDevice()
	{
		vkDeviceWaitIdle(m_vkbDevice.device);

		vmaDestroyAllocator(m_vmaAllocator);

		vkb::destroy_device(m_vkbDevice);
		vkb::destroy_instance(m_vkbInstance);
	}


	VulkanCommandBuffer VulkanRenderDevice::createVulkanCommandBuffer(
		const VulkanCommandBufferPoolType& commandBufferPoolType,
		const VulkanQueueCapability& vulkanQueueCapability)
	{
		auto vulkanCmdObject = m_vulkanCommandBufferManager.createVkCommandBuffer(commandBufferPoolType, vulkanQueueCapability);
		return VulkanCommandBuffer(*this, vulkanCmdObject.vkCommandBuffer, vulkanCmdObject.vulkanQueue.queueFamilyIndex, vulkanCmdObject.vulkanQueue.vkQueue);
	}

	VkResult VulkanRenderDevice::submitVulkanCommandBuffer(VulkanCommandBuffer& vulkanCommandBuffer, VkSubmitInfo& vkSubmitInfo, VkFence& vkFence)
	{
		return m_vulkanCommandBufferManager.submitVulkanCommandBuffer(vulkanCommandBuffer, vkSubmitInfo, vkFence);
	}



	VulkanBufferManager& VulkanRenderDevice::getVulkanBufferManager()
	{
		return static_cast<VulkanBufferManager&>(*m_bufferManager);
	}

	VulkanTextureManager& VulkanRenderDevice::getVulkanTextureManager()
	{
		return static_cast<VulkanTextureManager&>(*m_textureManager);
	}

	VulkanShaderManager& VulkanRenderDevice::getVulkanShaderManager()
	{
		return static_cast<VulkanShaderManager&>(*m_shaderManager);
	}


	VulkanTransferManager& VulkanRenderDevice::getVulkanTransferManager()
	{
		return static_cast<VulkanTransferManager&>(*m_transferManager);
	}

	VulkanPipelineManager& VulkanRenderDevice::getVulkanPipelineManager()
	{
		return static_cast<VulkanPipelineManager&>(*m_pipelineManager);
	}


	VulkanDescriptorSetManager& VulkanRenderDevice::getVulkanDescriptorSetManager()
	{
		return m_vulkanDescriptorSetManager;
	}

	VulkanPresentationSystem& VulkanRenderDevice::getVulkanPresentationSystem()
	{
		return static_cast<VulkanPresentationSystem&>(*m_presentationSystem);
	}



	VkSurfaceKHR VulkanRenderDevice::getVkSurfaceKHR()
	{
		return m_vkSurfaceKHR;
	}

	VkSurfaceKHR VulkanRenderDevice::createVkSurfaceKHR()
	{
		m_vkSurfaceKHR = m_vulkanSurfaceCreator.createVkSurfaceKHR(getVkInstance());
		return m_vkSurfaceKHR;
	}

	void VulkanRenderDevice::setRecreateVkSurfaceKHR(bool recreateVkSurfaceKHR)
	{
		m_recreateVkSurfaceKHR = recreateVkSurfaceKHR;
	}

	bool VulkanRenderDevice::recreateVkSurfaceKHR() const
	{
		return m_recreateVkSurfaceKHR;
	}


	void VulkanRenderDevice::waitTillGPUIdle() 
	{
		vkDeviceWaitIdle(m_vkbDevice.device);
	}


	VkFence VulkanRenderDevice::createVkFence(const bool signaled)
	{



		VkFenceCreateInfo fenceInfo{};
		fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
		fenceInfo.flags = signaled ? VK_FENCE_CREATE_SIGNALED_BIT : 0;

		VkFence vkFence;

		if (vkCreateFence(m_vkbDevice.device, &fenceInfo, nullptr, &vkFence) != VK_SUCCESS)
		{

			throw std::runtime_error("failed to create fence!");
		}


		return vkFence;
	}

	VkSemaphore VulkanRenderDevice::createVkSemaphore()
	{


		VkSemaphoreCreateInfo semaphoreCreateinfo{};
		semaphoreCreateinfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
		semaphoreCreateinfo.pNext = nullptr;
		semaphoreCreateinfo.flags = 0;

		VkSemaphore vkSemaphore;

		if (vkCreateSemaphore(m_vkbDevice.device, &semaphoreCreateinfo, nullptr, &vkSemaphore) != VK_SUCCESS)
		{
			throw std::runtime_error("failed to create semaphores!");
		}

		return vkSemaphore;
	}









	//Getters
	vkb::PhysicalDevice& VulkanRenderDevice::getvkbPhysicalDevice()
	{
		return m_vkbPhysicalDevice;
	}

	vkb::Device& VulkanRenderDevice::getvkbDevice()
	{
		return m_vkbDevice;
	}

	VkInstance VulkanRenderDevice::getVkInstance()
	{
		return m_vkbInstance.instance;
	}

	VkPhysicalDevice& VulkanRenderDevice::getVkPhysicalDevice()
	{
		return m_vkbPhysicalDevice.physical_device;
	}

	VkDevice& VulkanRenderDevice::getVkDevice()
	{
		return m_vkbDevice.device;
	}

	VmaAllocator& VulkanRenderDevice::getVmaAllocator()
	{
		return m_vmaAllocator;
	}
}