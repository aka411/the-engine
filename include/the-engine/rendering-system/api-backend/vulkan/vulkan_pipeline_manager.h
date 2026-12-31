#pragma once
#include <the-engine/rendering-system/rhi/i_pipeline_manager.h>
#include <volk.h>
#include <the-engine/platform/types/path.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/pipeline.h>
#include <the-engine/utils/slot_vector.h>
#include <map>
namespace TheEngine::RenderingSystem::VulkanBackend
{


	class VulkanRenderDevice;
	class VulkanShaderManager;
	class VulkanPipelineManager final : public IPipelineManager
	{
	private:

		VulkanRenderDevice& m_vulkanRenderDevice;
		VulkanShaderManager& m_vulkanShaderManager;

		SlotVector<VulkanPipelineObject> m_vulkanPipelineObjects;


		//VkPipelineLayout createVkPipelineLayout(const VkPipelineLayoutCreateInfo& vkPipelineLayoutCreateInfo);



		struct VulkanPipelineStateObjectCreateInfo
		{
			//TODO : add missing one or two states also

			StackVector<VkPipelineShaderStageCreateInfo, 20> shaderStages;//Inline It limit to 20

			StackVector<VkVertexInputBindingDescription, 16> vertexBindings;//Inline it limit it to 16
			StackVector<VkVertexInputAttributeDescription, 32> vertexAttributes;//Inline larger than 16, 16x

			StackVector<VkFormat, 9> colorFormats;//Inline 8 or 9
			StackVector<VkPipelineColorBlendAttachmentState, 9> blendAttachments;//Inline it 8 or 9
			StackVector<VkDynamicState, 5> dynamicStates;//Inline

		/////////
		// Before creating Pipeline Handle we create the VkPipelineLayout
			//Layout
			StackVector<VkDescriptorSetLayout, 4> vkDescriptorSetLayouts;

			StackVector < VkDescriptorSetLayoutCreateInfo ,4> vkDescriptorSetLayoutCreateInfos;///uses above vkDescriptorSetLayouts
			VkPushConstantRange vkPushConstantRange{};

			VkPipelineLayoutCreateInfo vkPipelineLayoutCreateInfo{};
		/////////

			//CreateInfos
			VkPipelineRenderingCreateInfo vkPipelineRenderingCreateInfo{};

			VkPipelineVertexInputStateCreateInfo vkPipelineVertexInputStateCreateInfo{};
			VkPipelineInputAssemblyStateCreateInfo vkPipelineInputAssemblyStateCreateInfo{};
			VkPipelineTessellationStateCreateInfo vkPipelineTessellationStateCreateInfo{};
			VkPipelineViewportStateCreateInfo vkPipelineViewportStateCreateInfo{};
			VkPipelineRasterizationStateCreateInfo vkPipelineRasterizationStateCreateInfo{};
			VkPipelineMultisampleStateCreateInfo vkPipelineMultisampleStateCreateInfo{};
			VkPipelineDepthStencilStateCreateInfo vkPipelineDepthStencilStateCreateInfo{};
			VkPipelineColorBlendStateCreateInfo vkPipelineColorBlendStateCreateInfo{};
			VkPipelineDynamicStateCreateInfo vkPipelineDynamicStateCreateInfo{};

		};
		void fillVkPipelineShaderStageCreateInfo(const PipelineStateObjectCreateInfo& src,VulkanPipelineStateObjectCreateInfo& dest);
		
		void  fillVkVertexInputBindingDescriptionAndVkVertexInputAttributeDescription(const PipelineStateObjectCreateInfo& src,VulkanPipelineStateObjectCreateInfo& dest);
		
		void fillVkColorAttachmentFormatAndBlendState(const PipelineStateObjectCreateInfo& src,VulkanPipelineStateObjectCreateInfo& dest);
		void fillVkDynamicState(const PipelineStateObjectCreateInfo& src,VulkanPipelineStateObjectCreateInfo& dest);

		void fillVkPipelineStates(const PipelineStateObjectCreateInfo& src, VulkanPipelineStateObjectCreateInfo& dest);
		//void fillVkPipelineLayout(const PipelineStateObjectCreateInfo& src, const PipelineLayout& pipelineLayout, VulkanPipelineStateObjectCreateInfo& dest);


	public:

		VulkanPipelineManager(VulkanRenderDevice& vulkanRenderDevice);


		PipelineHandle createPipeline(const PipelineStateObjectCreateInfo& pipelineStateObjectCreateInfo) override;
		
		VulkanPipelineObject getVulkanPipelineObject(const PipelineHandle pipelineHandle);
	};

}