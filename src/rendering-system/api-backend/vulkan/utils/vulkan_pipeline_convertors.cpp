#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_pipeline_convertors.h>
#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_type_convertors.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{

	//Helpers

	VkStencilOpState toVkStencilOpState(const StencilFaceState state)
	{
		VkStencilOpState vkState = {};
		vkState.failOp = toVkStencilOp(state.failOp);
		vkState.passOp = toVkStencilOp(state.passOp);
		vkState.depthFailOp = toVkStencilOp(state.depthFailOp);
		vkState.compareOp = toVkCompareOp(state.compareOp);
		vkState.compareMask = state.compareMask;
		vkState.writeMask = state.writeMask;
		vkState.reference = state.reference;
		return vkState;
	}






	//Main Methods


	VkPipelineRasterizationStateCreateInfo toVkPipelineRasterizationStateCreateInfo(const RasterizerState& rasterizerState)
	{
		const RasterizerState& state = rasterizerState;

		VkPipelineRasterizationStateCreateInfo rasterizer{};
		rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;

		rasterizer.depthClampEnable = VK_FALSE;
		rasterizer.rasterizerDiscardEnable = VK_FALSE;

		rasterizer.polygonMode = toVkPolygonMode(state.fillMode);
		rasterizer.lineWidth = state.lineWidth;
		rasterizer.cullMode = toVkCullModeFlags(state.cullMode);
		rasterizer.frontFace = toVkFrontFace(state.frontFace);

		// Depth Bias

		rasterizer.depthBiasEnable = toVkBool(state.depthBiasEnable);
		rasterizer.depthBiasConstantFactor = state.depthBiasConstant;
		rasterizer.depthBiasSlopeFactor = state.depthBiasSlopeFactor;
		rasterizer.depthBiasClamp = state.depthBiasClamp;

		return rasterizer;
	}


	VkPipelineDepthStencilStateCreateInfo toVkPipelineDepthStencilStateCreateInfo(const DepthStencilState& depthStencilState)
	{
		VkPipelineDepthStencilStateCreateInfo depthStencil{};
		depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;

		// Depth
		depthStencil.depthTestEnable = toVkBool(depthStencilState.depthTestEnable);
		depthStencil.depthWriteEnable = toVkBool(depthStencilState.depthWriteEnable);
		depthStencil.depthCompareOp = toVkCompareOp(depthStencilState.depthCompareOp);

		// Bounds Test (Engine abstraction doesn't currently expose this, defaulting to false)
		depthStencil.depthBoundsTestEnable =  VK_FALSE;

		// Stencil
		depthStencil.stencilTestEnable = toVkBool(depthStencilState.stencilTestEnable);
		depthStencil.front = toVkStencilOpState(depthStencilState.stencilFront);
		depthStencil.back = toVkStencilOpState(depthStencilState.stencilBack);

		return depthStencil;
	}

	VkPipelineMultisampleStateCreateInfo toVkPipelineMultisampleStateCreateInfo(const MultisampleState& multisampleState)
	{

		VkPipelineMultisampleStateCreateInfo vkPipelineMultisampleStateCreateInfo{};
		vkPipelineMultisampleStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;

		vkPipelineMultisampleStateCreateInfo.alphaToCoverageEnable = toVkBool(multisampleState.alphaToCoverageEnable);
		vkPipelineMultisampleStateCreateInfo.alphaToOneEnable = toVkBool(multisampleState.alphaToOneEnable);
		vkPipelineMultisampleStateCreateInfo.minSampleShading = multisampleState.minSampleShading;
		vkPipelineMultisampleStateCreateInfo.rasterizationSamples = toVkSampleCountFlagBits(multisampleState.sampleCountBit);
		vkPipelineMultisampleStateCreateInfo.sampleShadingEnable = toVkBool(multisampleState.sampleShadingEnable);


		return vkPipelineMultisampleStateCreateInfo;

	}

}