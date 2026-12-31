#include <the-engine/rendering-system/api-backend/vulkan/vulkan_descriptor_set_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/vulkan_profile_limits.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{


	void VulkanDescriptorSetManager::setUpBindlessCombinedSamplerDescriptorSet()
	{



		VkDescriptorPoolSize imagePoolSizes[] =
		{
			{ VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, MAX_BINDLESS_IMAGES }
		};

		VkDescriptorPoolCreateInfo imagePoolInfo{};
		imagePoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
		imagePoolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT;
		imagePoolInfo.maxSets = 1;
		imagePoolInfo.poolSizeCount = 1;
		imagePoolInfo.pPoolSizes = imagePoolSizes;


		if (vkCreateDescriptorPool(m_vulkanRenderDevice.getVkDevice(), &imagePoolInfo, nullptr, &m_bindlessImageVkDescriptorPool) != VK_SUCCESS)
		{
			assert(false && "Failed to create bindless descriptor pool!");
		}


		VkDescriptorSetLayoutBinding binding{};
		binding.binding = 0;
		binding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		binding.descriptorCount = MAX_BINDLESS_IMAGES;
		binding.stageFlags = BINDLESS_COMBINED_SAMPLER_VK_SHADER_STAGES;

		VkDescriptorBindingFlags flags =
			VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT |
			VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT |
			VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT;

		VkDescriptorSetLayoutBindingFlagsCreateInfo layoutFlags{};
		layoutFlags.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO;
		layoutFlags.bindingCount = 1;
		layoutFlags.pBindingFlags = &flags;

		VkDescriptorSetLayoutCreateInfo layoutInfo{};
		layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
		layoutInfo.pNext = &layoutFlags;
		layoutInfo.bindingCount = 1;
		layoutInfo.pBindings = &binding;
		layoutInfo.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT;




		vkCreateDescriptorSetLayout(m_vulkanRenderDevice.getVkDevice(), &layoutInfo, nullptr, &m_bindlessImagevkDescriptorSetLayout);



		VkDescriptorSetVariableDescriptorCountAllocateInfo variableCountInfo{};
		variableCountInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO;
		variableCountInfo.descriptorSetCount = 1;
		variableCountInfo.pDescriptorCounts = &MAX_BINDLESS_IMAGES;

		VkDescriptorSetAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
		allocInfo.pNext = &variableCountInfo;
		allocInfo.descriptorPool = m_bindlessImageVkDescriptorPool;
		allocInfo.descriptorSetCount = 1;
		allocInfo.pSetLayouts = &m_bindlessImagevkDescriptorSetLayout;


		vkAllocateDescriptorSets(m_vulkanRenderDevice.getVkDevice(), &allocInfo, &m_bindlessImageVkDescriptorSet);


	}

	VulkanDescriptorSetManager::VulkanDescriptorSetManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice)
	{
	
	}

	void VulkanDescriptorSetManager::initialize()
	{
		setUpBindlessCombinedSamplerDescriptorSet();
	}


	VkPipelineLayout VulkanDescriptorSetManager::createVkPipelineLayout(const std::map<uint8_t, std::map<uint16_t, VkDescriptorSetLayoutBinding>>& descriptorBindingMap, const VkPushConstantRange& pushConstantRange)
	{


		//four max
		std::vector<VkDescriptorSetLayout> vkDescriptorSetLayouts;
		vkDescriptorSetLayouts.reserve(descriptorBindingMap.size());
	

		VkPipelineLayout vkPipelineLayout{};

		for (auto& set : descriptorBindingMap)
		{
			if (set.second.at(0).descriptorType == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER)
			{
				vkDescriptorSetLayouts.push_back(getBindlessImageVkDescriptorSetLayout());
				continue;
			}

			std::vector<VkDescriptorSetLayoutBinding> vkDescriptorSetLayoutBinding;
		
			for (auto& binding : set.second)
			{
				vkDescriptorSetLayoutBinding.push_back(binding.second);
			}

			VkDescriptorSetLayoutCreateInfo vkDescriptorSetLayoutCreateInfo{};
			vkDescriptorSetLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
			vkDescriptorSetLayoutCreateInfo.bindingCount = vkDescriptorSetLayoutBinding.size();
			vkDescriptorSetLayoutCreateInfo.pBindings = vkDescriptorSetLayoutBinding.data();
			VkDescriptorSetLayout vkDescriptorSetLayout{};

			vkCreateDescriptorSetLayout(m_vulkanRenderDevice.getVkDevice(), &vkDescriptorSetLayoutCreateInfo,nullptr, &vkDescriptorSetLayout);

			vkDescriptorSetLayouts.push_back(vkDescriptorSetLayout);
	
		}

		VkPipelineLayoutCreateInfo vkPipelineLayoutCreateInfo{};
		vkPipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		vkPipelineLayoutCreateInfo.setLayoutCount = vkDescriptorSetLayouts.size();
		vkPipelineLayoutCreateInfo.pSetLayouts = vkDescriptorSetLayouts.data();
		vkPipelineLayoutCreateInfo.pushConstantRangeCount = 1;
		vkPipelineLayoutCreateInfo.pPushConstantRanges = &pushConstantRange;
		vkCreatePipelineLayout(m_vulkanRenderDevice.getVkDevice(),&vkPipelineLayoutCreateInfo,nullptr, &vkPipelineLayout);



		return vkPipelineLayout;
	}



	VkDescriptorSet VulkanDescriptorSetManager::createVkDescriptorSet(const VulkanDescriptorPoolType vulkanDescriptorPoolType, const VkDescriptorSetLayoutCreateInfo vkDescriptorSetLayoutCreateInfo)
	{
		assert(false && "TODO");
		return VkDescriptorSet{};
	}

	void VulkanDescriptorSetManager::resetPool(const VulkanDescriptorPoolType vulkanDescriptorPoolType)
	{
		assert(false && "TODO");
	}

	const VkDescriptorSet& VulkanDescriptorSetManager::getBindlessImageVkDescriptorSet() const
	{
		return m_bindlessImageVkDescriptorSet;
	}

	const VkDescriptorSetLayout& VulkanDescriptorSetManager::getBindlessImageVkDescriptorSetLayout() const
	{
		return m_bindlessImagevkDescriptorSetLayout;
	}


}