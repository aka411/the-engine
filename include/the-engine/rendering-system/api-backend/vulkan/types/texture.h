#pragma once
#include <volk.h>
#include <vk_mem_alloc.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{

	struct VulkanTexture
	{
		TextureCreateInfo createinfo{};

		VkImage vkImage{};
		VkImageView vkImageView{};
		VmaAllocation vmaAllocation{};
		uint64_t bindlessSlotIndex{};
	};





}