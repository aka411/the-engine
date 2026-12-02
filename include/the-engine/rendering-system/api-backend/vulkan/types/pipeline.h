#pragma once
#include <volk.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{

	struct VulkanPipelineObject
	{

		VkShaderStageFlags pushConstantShaderStageFlags{};

		VkPipelineLayout vkPipelineLayout{};//reusable

		VkPipeline vkPipeline{};
	};

}