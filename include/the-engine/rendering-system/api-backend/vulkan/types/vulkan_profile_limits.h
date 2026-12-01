#pragma once
#include <volk.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{

	constexpr uint8_t BINDLESS_COMBINED_SAMPLER_SET_INDEX{ 0 };
	constexpr uint8_t BINDLESS_COMBINED_SAMPLER_BINDING_POINT{ 0 };

	constexpr VkShaderStageFlags BINDLESS_COMBINED_SAMPLER_VK_SHADER_STAGES{ VK_SHADER_STAGE_ALL };


	constexpr uint32_t MAX_BINDLESS_IMAGES{ 4096 };



	constexpr uint32_t PUSH_CONSTANT_ABSOLUTE_OFFSET{ 0 };
	constexpr uint32_t PUSH_CONSTANT_MAX_SIZE{ 128 }; // 128 Bytes



}