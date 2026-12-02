#include <the-engine/rendering-system/api-backend/vulkan/vulkan_pipeline_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_shader_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_type_convertors.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{


	/*
	VkPipelineLayout VulkanPipelineManager::createVkPipelineLayout(const std::map<uint8_t, std::map<uint16_t, VkDescriptorSetLayoutBinding>>& descriptorBindingMap)
	{
		//Vulkan Calls

		//VkPipelineLayout vkPipelineLayout{};
		//vkCreatePipelineLayout(m_vulkanRenderDevice.getVkDevice(), &vkPipelineLayoutCreateInfo,nullptr, &vkPipelineLayout);
		
		return m_vulkanRenderDevice.getVulkanDescriptorSetManager().createVkPipelineLayout(descriptorBindingMap);
	}
	*/




	void VulkanPipelineManager::fillVkPipelineShaderStageCreateInfo(const PipelineStateObjectCreateInfo& src, VulkanPipelineStateObjectCreateInfo& dest)
	{
		//SHADER STAGES
		const auto vulkanShaderObject = m_vulkanShaderManager.getVulkanShader(src.shaderHandle);



		const char* SHADER_ENTRY_POINT_NAME = "main";//Careful 

		for (const auto& vulkanShaderStage : vulkanShaderObject.vulkanShaderStageList)
		{

			VkPipelineShaderStageCreateInfo shader{};
			shader.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
			shader.pNext = nullptr;
			shader.flags = 0;
			shader.pSpecializationInfo = nullptr;

			shader.stage = vulkanShaderStage.vkShaderStageFlagBit;
			shader.module = vulkanShaderStage.vkShaderModule;
			shader.pName = SHADER_ENTRY_POINT_NAME;

			dest.shaderStages.pushBack(shader);

		}
	}

	void VulkanPipelineManager::fillVkVertexInputBindingDescriptionAndVkVertexInputAttributeDescription(const PipelineStateObjectCreateInfo& src, VulkanPipelineStateObjectCreateInfo& dest)
	{
		// VERTEX INPUT

		const auto& vertexLayout = src.vertexLayout;


		for (auto& srcBinding : vertexLayout.getVertexBufferBindings())
		{
			VkVertexInputBindingDescription vkVertexInputBindingDescription{};
			vkVertexInputBindingDescription.binding = srcBinding.binding;
			vkVertexInputBindingDescription.stride = srcBinding.stride;
			//vkVertexInputBindingDescription.inputRate  srcBinding.isInstanced;

			dest.vertexBindings.pushBack(vkVertexInputBindingDescription);
		}



		for (auto& srcAttribute : vertexLayout.getVertexAttributes())
		{
			VkVertexInputAttributeDescription vkVertexInputAttributeDescription{};
			vkVertexInputAttributeDescription.binding = srcAttribute.binding;
			vkVertexInputAttributeDescription.format = toVkFormat(srcAttribute.format);
			vkVertexInputAttributeDescription.location = srcAttribute.location;
			vkVertexInputAttributeDescription.offset = srcAttribute.offset;

			dest.vertexAttributes.pushBack(vkVertexInputAttributeDescription);
		}



		auto& vkPipelineVertexInputStateCreateInfo = dest.vkPipelineVertexInputStateCreateInfo;
		vkPipelineVertexInputStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
		vkPipelineVertexInputStateCreateInfo.pNext = nullptr;
		vkPipelineVertexInputStateCreateInfo.flags = 0;

		//This we need to explicity get
		vkPipelineVertexInputStateCreateInfo.vertexBindingDescriptionCount = static_cast<uint32_t>(dest.vertexBindings.size());
		vkPipelineVertexInputStateCreateInfo.pVertexBindingDescriptions = dest.vertexBindings.data();

		vkPipelineVertexInputStateCreateInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(dest.vertexAttributes.size());
		vkPipelineVertexInputStateCreateInfo.pVertexAttributeDescriptions = dest.vertexAttributes.data();
	}


	void VulkanPipelineManager::fillVkColorAttachmentFormatAndBlendState(const PipelineStateObjectCreateInfo& src, VulkanPipelineStateObjectCreateInfo& dest)
	{


		for (uint32_t i = 0; i < src.renderOutputConfiguration.colorAttachments.size(); ++i)
		{
			auto& srcColorAttachment = src.renderOutputConfiguration.colorAttachments[i];
			auto& srcColorAttachmentBlendStates = src.renderOutputConfiguration.colorAttachmentBlendStates[i];


			VkPipelineColorBlendAttachmentState vkPipelineColorBlendAttachmentState{};

			vkPipelineColorBlendAttachmentState.colorWriteMask = static_cast<VkColorComponentFlags>(srcColorAttachmentBlendStates.colorWriteMask);
			vkPipelineColorBlendAttachmentState.blendEnable = toVkBool(srcColorAttachmentBlendStates.blendEnable);

			vkPipelineColorBlendAttachmentState.srcColorBlendFactor = toVkBlendFactor(srcColorAttachmentBlendStates.srcColorBlendFactor);
			vkPipelineColorBlendAttachmentState.dstColorBlendFactor = toVkBlendFactor(srcColorAttachmentBlendStates.dstColorBlendFactor);
			vkPipelineColorBlendAttachmentState.colorBlendOp = toVkBlendOp(srcColorAttachmentBlendStates.colorBlendOp);

			vkPipelineColorBlendAttachmentState.srcAlphaBlendFactor = toVkBlendFactor(srcColorAttachmentBlendStates.srcAlphaBlendFactor);
			vkPipelineColorBlendAttachmentState.dstAlphaBlendFactor = toVkBlendFactor(srcColorAttachmentBlendStates.dstAlphaBlendFactor);
			vkPipelineColorBlendAttachmentState.alphaBlendOp = toVkBlendOp(srcColorAttachmentBlendStates.alphaBlendOp);


			dest.blendAttachments.pushBack(vkPipelineColorBlendAttachmentState);
			dest.colorFormats.pushBack(toVkFormat(srcColorAttachment.colorFormat));
		}



		auto& vkPipelineColorBlendStateCreateInfo = dest.vkPipelineColorBlendStateCreateInfo;
		vkPipelineColorBlendStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
		vkPipelineColorBlendStateCreateInfo.flags = 0;
		vkPipelineColorBlendStateCreateInfo.pNext = nullptr;

		vkPipelineColorBlendStateCreateInfo.attachmentCount = static_cast<uint32_t>(dest.blendAttachments.size());
		vkPipelineColorBlendStateCreateInfo.pAttachments = dest.blendAttachments.data();


		//DYNAMIC RENDERING

		auto& vkPipelineRenderingCreateInfo = dest.vkPipelineRenderingCreateInfo;
		vkPipelineRenderingCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
		vkPipelineRenderingCreateInfo.pNext = nullptr;
		vkPipelineRenderingCreateInfo.colorAttachmentCount = dest.colorFormats.size();
		vkPipelineRenderingCreateInfo.pColorAttachmentFormats = dest.colorFormats.data();

		const auto& srcRenderConfig = src.renderOutputConfiguration;
		vkPipelineRenderingCreateInfo.depthAttachmentFormat = (srcRenderConfig.hasDepth) ? toVkFormat(srcRenderConfig.depthStencilAttachment.colorFormat) : VK_FORMAT_UNDEFINED;
		vkPipelineRenderingCreateInfo.stencilAttachmentFormat = (srcRenderConfig.hasStencil) ? toVkFormat(srcRenderConfig.depthStencilAttachment.colorFormat) : VK_FORMAT_UNDEFINED;

	}

	void VulkanPipelineManager::fillVkDynamicState(const PipelineStateObjectCreateInfo& src, VulkanPipelineStateObjectCreateInfo& dest)
	{

		//VIEWPORT / DYNAMIC STATE
		auto& vkPipelineViewportStateCreateInfo = dest.vkPipelineViewportStateCreateInfo;
		vkPipelineViewportStateCreateInfo.flags = 0;
		vkPipelineViewportStateCreateInfo.pNext = nullptr;
		vkPipelineViewportStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;

		//HARDCODED FOR NOW
		vkPipelineViewportStateCreateInfo.viewportCount = 1;
		vkPipelineViewportStateCreateInfo.pViewports = nullptr;

		vkPipelineViewportStateCreateInfo.scissorCount = 1;
		vkPipelineViewportStateCreateInfo.pScissors = nullptr;


		auto& vkPipelineDynamicStateCreateInfo = dest.vkPipelineDynamicStateCreateInfo;
		vkPipelineDynamicStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
		vkPipelineDynamicStateCreateInfo.pNext = nullptr;
		vkPipelineDynamicStateCreateInfo.flags = 0;

		dest.dynamicStates.pushBack(VK_DYNAMIC_STATE_VIEWPORT);
		dest.dynamicStates.pushBack(VK_DYNAMIC_STATE_SCISSOR);

		vkPipelineDynamicStateCreateInfo.dynamicStateCount = dest.dynamicStates.size();
		vkPipelineDynamicStateCreateInfo.pDynamicStates = dest.dynamicStates.data();


	}


	void VulkanPipelineManager::fillVkPipelineStates(const PipelineStateObjectCreateInfo& src, VulkanPipelineStateObjectCreateInfo& dest)
	{
		//FIXED FUNCTIONS


		auto& vkPipelineInputAssemblyStateCreateInfo = dest.vkPipelineInputAssemblyStateCreateInfo;
		vkPipelineInputAssemblyStateCreateInfo.flags = 0;
		vkPipelineInputAssemblyStateCreateInfo.pNext = nullptr;
		vkPipelineInputAssemblyStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
		vkPipelineInputAssemblyStateCreateInfo.topology = toVkPrimitiveTopology(src.pipelineStateConfiguration.topology);
		//vkPipelineInputAssemblyStateCreateInfo.primitiveRestartEnable




		auto& vkPipelineRasterizationStateCreateInfo = dest.vkPipelineRasterizationStateCreateInfo;
		vkPipelineRasterizationStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
		vkPipelineRasterizationStateCreateInfo.pNext = nullptr;
		vkPipelineRasterizationStateCreateInfo.flags = 0;

		auto& srcRasterizerState = src.pipelineStateConfiguration.rasterizerState;
		vkPipelineRasterizationStateCreateInfo.depthBiasClamp = srcRasterizerState.depthBiasClamp;
		vkPipelineRasterizationStateCreateInfo.depthBiasConstantFactor = srcRasterizerState.depthBiasConstant;
		vkPipelineRasterizationStateCreateInfo.depthBiasEnable = toVkBool(srcRasterizerState.depthBiasEnable);
		vkPipelineRasterizationStateCreateInfo.depthBiasSlopeFactor = srcRasterizerState.depthBiasSlopeFactor;
		vkPipelineRasterizationStateCreateInfo.depthClampEnable = toVkBool(srcRasterizerState.depthClampEnable);
		vkPipelineRasterizationStateCreateInfo.cullMode = toVkCullModeFlags(srcRasterizerState.cullMode);

		vkPipelineRasterizationStateCreateInfo.frontFace = toVkFrontFace(srcRasterizerState.frontFace);
		vkPipelineRasterizationStateCreateInfo.lineWidth = srcRasterizerState.lineWidth;
		vkPipelineRasterizationStateCreateInfo.polygonMode = toVkPolygonMode(srcRasterizerState.fillMode);//VK_POLYGON_MODE_FILL;// srcRasterizerState.;
		vkPipelineRasterizationStateCreateInfo.rasterizerDiscardEnable = toVkBool(srcRasterizerState.rasterizerDiscardEnable);



		auto& vkPipelineMultisampleStateCreateInfo = dest.vkPipelineMultisampleStateCreateInfo;
		vkPipelineMultisampleStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
		vkPipelineMultisampleStateCreateInfo.pNext = nullptr;
		vkPipelineMultisampleStateCreateInfo.flags = 0;

		auto& srcMultisampleState = src.pipelineStateConfiguration.multisampleState;
		vkPipelineMultisampleStateCreateInfo.sampleShadingEnable = toVkBool(srcMultisampleState.sampleShadingEnable);
		vkPipelineMultisampleStateCreateInfo.minSampleShading = srcMultisampleState.minSampleShading;
		vkPipelineMultisampleStateCreateInfo.pSampleMask = nullptr;
		vkPipelineMultisampleStateCreateInfo.rasterizationSamples = toVkSampleCountFlagBits(srcMultisampleState.sampleCountBit);

		vkPipelineMultisampleStateCreateInfo.alphaToCoverageEnable = toVkBool(srcMultisampleState.alphaToCoverageEnable);
		vkPipelineMultisampleStateCreateInfo.alphaToOneEnable = toVkBool(srcMultisampleState.alphaToOneEnable);





		auto& vkPipelineDepthStencilStateCreateInfo = dest.vkPipelineDepthStencilStateCreateInfo;
		vkPipelineDepthStencilStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
		vkPipelineDepthStencilStateCreateInfo.pNext = nullptr;
		vkPipelineDepthStencilStateCreateInfo.flags = 0;


		auto& srcDepthStencilState = src.pipelineStateConfiguration.depthStencilState;

		vkPipelineDepthStencilStateCreateInfo.stencilTestEnable = toVkBool(srcDepthStencilState.stencilTestEnable);
		//vkPipelineDepthStencilStateCreateInfo.back = toVkStencilOpState(srcDepthStencilState.stencilBack);
		//vkPipelineDepthStencilStateCreateInfo.front = toVkStencilOpState(srcDepthStencilState.stencilFront);

		//vkPipelineDepthStencilStateCreateInfo.depthBoundsTestEnable = ;
		//vkPipelineDepthStencilStateCreateInfo.maxDepthBounds = srcDepthStencilState.;
		//vkPipelineDepthStencilStateCreateInfo.minDepthBounds = srcDepthStencilState.;

		vkPipelineDepthStencilStateCreateInfo.depthCompareOp = toVkCompareOp(srcDepthStencilState.depthCompareOp);
		vkPipelineDepthStencilStateCreateInfo.depthTestEnable = toVkBool(srcDepthStencilState.depthTestEnable);
		vkPipelineDepthStencilStateCreateInfo.depthWriteEnable = toVkBool(srcDepthStencilState.depthWriteEnable);

	}




	VulkanPipelineManager::VulkanPipelineManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice),
		m_vulkanShaderManager(vulkanRenderDevice.getVulkanShaderManager())
	{

	}


	PipelineHandle VulkanPipelineManager::createPipeline(const PipelineStateObjectCreateInfo& pipelineStateObjectCreateInfo)
	{



		// LOCAL DATA STORAGE
		VulkanPipelineStateObjectCreateInfo vulkanPipelineStateObjectCreateInfo{};



		fillVkPipelineShaderStageCreateInfo(pipelineStateObjectCreateInfo, vulkanPipelineStateObjectCreateInfo);

		fillVkVertexInputBindingDescriptionAndVkVertexInputAttributeDescription(pipelineStateObjectCreateInfo, vulkanPipelineStateObjectCreateInfo);


		fillVkColorAttachmentFormatAndBlendState(pipelineStateObjectCreateInfo, vulkanPipelineStateObjectCreateInfo);
		fillVkDynamicState(pipelineStateObjectCreateInfo, vulkanPipelineStateObjectCreateInfo);

		fillVkPipelineStates(pipelineStateObjectCreateInfo, vulkanPipelineStateObjectCreateInfo);

		//fillVkPipelineLayout(pipelineStateObjectCreateInfo, vulkanShaderObject.pipelineLayout, vulkanPipelineStateObjectCreateInfo);


		VkGraphicsPipelineCreateInfo vkGraphicsPipelineCreateInfo{};
		vkGraphicsPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
		vkGraphicsPipelineCreateInfo.pNext = nullptr;
		vkGraphicsPipelineCreateInfo.flags = 0;
		vkGraphicsPipelineCreateInfo.stageCount = vulkanPipelineStateObjectCreateInfo.shaderStages.size();
		vkGraphicsPipelineCreateInfo.pStages = vulkanPipelineStateObjectCreateInfo.shaderStages.data();


		vkGraphicsPipelineCreateInfo.pVertexInputState = &vulkanPipelineStateObjectCreateInfo.vkPipelineVertexInputStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pInputAssemblyState = &vulkanPipelineStateObjectCreateInfo.vkPipelineInputAssemblyStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pTessellationState = &vulkanPipelineStateObjectCreateInfo.vkPipelineTessellationStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pViewportState = &vulkanPipelineStateObjectCreateInfo.vkPipelineViewportStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pRasterizationState = &vulkanPipelineStateObjectCreateInfo.vkPipelineRasterizationStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pMultisampleState = &vulkanPipelineStateObjectCreateInfo.vkPipelineMultisampleStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pDepthStencilState = &vulkanPipelineStateObjectCreateInfo.vkPipelineDepthStencilStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pColorBlendState = &vulkanPipelineStateObjectCreateInfo.vkPipelineColorBlendStateCreateInfo;
		vkGraphicsPipelineCreateInfo.pDynamicState = &vulkanPipelineStateObjectCreateInfo.vkPipelineDynamicStateCreateInfo;

	
		//We need to create layout
		auto& vulkanShaderObject = m_vulkanShaderManager.getVulkanShader(pipelineStateObjectCreateInfo.shaderHandle);
		
		vkGraphicsPipelineCreateInfo.layout = vulkanShaderObject.vkPipelineLayout;
		vkGraphicsPipelineCreateInfo.pNext = &vulkanPipelineStateObjectCreateInfo.vkPipelineRenderingCreateInfo;
		/*
		vkGraphicsPipelineCreateInfo.renderPass = ;
		vkGraphicsPipelineCreateInfo.subpass = ;
		vkGraphicsPipelineCreateInfo.basePipelineHandle = ;
		vkGraphicsPipelineCreateInfo.basePipelineIndex = ;
		*/

		VkPipeline vkPipeline{};
		vkCreateGraphicsPipelines(m_vulkanRenderDevice.getVkDevice(), VK_NULL_HANDLE, 1, &vkGraphicsPipelineCreateInfo,
			nullptr, &vkPipeline);

		VulkanPipelineObject vulkanPipelineObject{};
		vulkanPipelineObject.vkPipeline = vkPipeline;
		vulkanPipelineObject.vkPipelineLayout = vulkanShaderObject.vkPipelineLayout;
		vulkanPipelineObject.pushConstantShaderStageFlags = vulkanShaderObject.pushConstantVkShaderStageFlags;
		//vkPipelineLayout
		//vkDescriptorSetLayouts note plural

		PipelineHandle pipelineHandle;
		pipelineHandle.id = m_vulkanPipelineObjects.addItem(vulkanPipelineObject);

		return pipelineHandle;
	}

	VulkanPipelineObject VulkanPipelineManager::getVulkanPipelineObject(const PipelineHandle pipelineHandle)
	{
		return m_vulkanPipelineObjects[pipelineHandle.id];
	}


}