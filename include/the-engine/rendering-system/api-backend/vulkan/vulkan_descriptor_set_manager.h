#pragma once
#include <volk.h>
#include <map>

namespace TheEngine::RenderingSystem::VulkanBackend
{
	//Pool type
	//Per Frame Pools
	//Descriptor Layout tracking
	//Descriptor Set Creation
	class VulkanRenderDevice;
	class VulkanDescriptorSetManager
	{
	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		VkDescriptorPool m_bindlessImageVkDescriptorPool{ VK_NULL_HANDLE };
		VkDescriptorSetLayout m_bindlessImagevkDescriptorSetLayout{ VK_NULL_HANDLE };
		VkDescriptorSet m_bindlessImageVkDescriptorSet{ VK_NULL_HANDLE };




		void setUpBindlessCombinedSamplerDescriptorSet();

	public:

		VulkanDescriptorSetManager(VulkanRenderDevice& vulkanRenderDevice);
		void initialize();

		VkPipelineLayout createVkPipelineLayout(const std::map<uint8_t, std::map<uint16_t, VkDescriptorSetLayoutBinding>>& descriptorBindingMap, const VkPushConstantRange& pushConstantRange);



		enum class VulkanDescriptorPoolType
		{
			STATIC,
			DYNAMIC,

		};
		VkDescriptorSet createVkDescriptorSet(const VulkanDescriptorPoolType vulkanDescriptorPoolType, const VkDescriptorSetLayoutCreateInfo vkDescriptorSetLayoutCreateInfo);
		void resetPool(const VulkanDescriptorPoolType vulkanDescriptorPoolType);

		const VkDescriptorSet& getBindlessImageVkDescriptorSet() const;
		const VkDescriptorSetLayout& getBindlessImageVkDescriptorSetLayout() const;
	};


}