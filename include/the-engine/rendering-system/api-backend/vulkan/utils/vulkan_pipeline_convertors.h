#pragma once
#include <volk.h>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{

	VkPipelineRasterizationStateCreateInfo toVkPipelineRasterizationStateCreateInfo(const RasterizerState& rasterizerState);

	VkPipelineDepthStencilStateCreateInfo toVkPipelineDepthStencilStateCreateInfo(const DepthStencilState& depthStencilState);

	VkPipelineMultisampleStateCreateInfo toVkPipelineMultisampleStateCreateInfo(const MultisampleState& multisampleState);

}