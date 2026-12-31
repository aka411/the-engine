#pragma once
#include <array>
#include <the-engine/utils/stack_vector.h>

#include<volk.h>

namespace TheEngine::RenderingSystem
{
	class Framebuffer;
}

namespace TheEngine::RenderingSystem::VulkanBackend
{

	struct VulkanRenderingInfo
	{
		StackVector<VkRenderingAttachmentInfo, 8> vkRenderingColorAttachmentInfos{};

		VkRenderingAttachmentInfo vkRenderingDepthAttachmentInfo{};
		VkRenderingAttachmentInfo vkRenderingStencilAttachmentInfo{};

		VkRenderingInfo vkRenderingInfo{};
	};

	class VulkanTextureManager;
	void toVulkanRenderingInfo(
		VulkanRenderingInfo& vulkanRenderingInfo,
		const Framebuffer& framebuffer,
		VulkanTextureManager& vulkanTextureManager,
		VkImageView vkImageViewSwapchain
		);

}