#pragma once
#include <volk.h>
#include <the-engine/rendering-system/types/resource.h>
#include <the-engine/rendering-system/types/pipeline/pipeline_data_structures.h>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{


	VkBool32 toVkBool(const bool value);
	VkFormat toVkFormat(const TheEngine::RenderingSystem::ResourceFormat format);

	VkBlendFactor toVkBlendFactor(const BlendFactor factor);
	VkBlendOp toVkBlendOp(const BlendOp op);


	VkCullModeFlags toVkCullModeFlags(const CullMode mode);
	VkCompareOp toVkCompareOp(const CompareOp op);
	VkStencilOp toVkStencilOp(const StencilOp op);

	VkPolygonMode toVkPolygonMode(const FillMode mode);
	VkFrontFace toVkFrontFace(const FrontFace face);

	VkSampleCountFlagBits toVkSampleCountFlagBits(const SampleCountBit sampleCountBit);
	

	VkImageUsageFlags toVkImageUsageFlags(const TextureUsageFlags flags);
	VkImageLayout toVkImageLayout(const TextureLayout layout);


	VkShaderStageFlagBits toVkShaderStageFlagBits(const ShaderStageFlagBit shaderStageFlagBit);

	VkPrimitiveTopology toVkPrimitiveTopology(const PrimitiveTopology primitiveTopology);

	VkShaderStageFlags toVkShaderStageFlags(const ShaderStageFlags& shaderStageFlags);
}