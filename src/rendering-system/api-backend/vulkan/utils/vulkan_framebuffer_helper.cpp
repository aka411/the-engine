#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_framebuffer_helper.h>
#include <volk.h>

#include <the-engine/rendering-system/rhi/framebuffer.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_texture_manager.h>

namespace
{
	using namespace TheEngine::RenderingSystem;

	VkAttachmentLoadOp toVkAttachmentLoadOp(const AttachmentLoadOp op)
	{
		switch (op)
		{
		case AttachmentLoadOp::LOAD:      return VK_ATTACHMENT_LOAD_OP_LOAD;
		case AttachmentLoadOp::CLEAR:     return VK_ATTACHMENT_LOAD_OP_CLEAR;
		case AttachmentLoadOp::DONT_CARE:  return VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		default:                          return VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		}
	}

	VkAttachmentStoreOp toVkAttachmentStoreOp(const AttachmentStoreOp op)
	{
		switch (op)
		{
		case AttachmentStoreOp::STORE:     return VK_ATTACHMENT_STORE_OP_STORE;
		case AttachmentStoreOp::DONT_CARE: return VK_ATTACHMENT_STORE_OP_DONT_CARE;
		case AttachmentStoreOp::NONE:      return VK_ATTACHMENT_STORE_OP_NONE;
		default:                           return VK_ATTACHMENT_STORE_OP_DONT_CARE;
		}
	}

	VkResolveModeFlagBits toVkResolveModeFlagBits(const AttachmentResolveMode resolveMode)
	{
		switch (resolveMode)
		{
		case AttachmentResolveMode::NONE:        return VK_RESOLVE_MODE_NONE;
		case AttachmentResolveMode::SAMPLE_ZERO: return VK_RESOLVE_MODE_SAMPLE_ZERO_BIT;
		case AttachmentResolveMode::AVERAGE:     return VK_RESOLVE_MODE_AVERAGE_BIT;
		case AttachmentResolveMode::MIN:         return VK_RESOLVE_MODE_MIN_BIT;
		case AttachmentResolveMode::MAX:         return VK_RESOLVE_MODE_MAX_BIT;
		default:                                 return VK_RESOLVE_MODE_NONE;
		}
	}

}







namespace TheEngine::RenderingSystem::VulkanBackend
{



	void toVulkanRenderingInfo(
		VulkanRenderingInfo& vulkanRenderingInfo,
		const RenderingSystem::Framebuffer& framebuffer,
		VulkanTextureManager& vulkanTextureManager,
		VkImageView vkImageViewSwapchain
		)
	{


		auto getVkImageView = [&](const TextureHandle textureHandle) -> VkImageView
			{
				return vulkanTextureManager.getVulkanTexture(textureHandle).vkImageView;
			};



		if (framebuffer.enabledMSAA())
		{

			auto& colorAttachments = framebuffer.getColorAttachments();
			auto& resolveAttachments = framebuffer.getResolveAttachments();


			for (uint32_t i = 0; i < colorAttachments.size(); ++i)
			{
				const auto& colorAttachment = colorAttachments[i];
				const auto& resolveAttachment = resolveAttachments[i];

				VkRenderingAttachmentInfo vkRenderingColorAttachmentInfo{};

				vkRenderingColorAttachmentInfo.sType = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
				vkRenderingColorAttachmentInfo.imageView = getVkImageView(colorAttachment.textureHandle);
				vkRenderingColorAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
				vkRenderingColorAttachmentInfo.loadOp = toVkAttachmentLoadOp(colorAttachment.attachmentOperations.load);
				vkRenderingColorAttachmentInfo.storeOp = toVkAttachmentStoreOp(colorAttachment.attachmentOperations.store);
				vkRenderingColorAttachmentInfo.clearValue = { colorAttachment.clearValue.colour.x, colorAttachment.clearValue.colour.y, colorAttachment.clearValue.colour.z, colorAttachment.clearValue.colour.w };



				vkRenderingColorAttachmentInfo.resolveImageView = (resolveAttachment.renderAttachmentInfo.isSwapchain) ?   vkImageViewSwapchain: getVkImageView(resolveAttachment.renderAttachmentInfo.textureHandle);
				vkRenderingColorAttachmentInfo.resolveImageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;//????????
				vkRenderingColorAttachmentInfo.resolveMode = toVkResolveModeFlagBits(resolveAttachment.attachmentResolveMode);

				vulkanRenderingInfo.vkRenderingColorAttachmentInfos.pushBack(vkRenderingColorAttachmentInfo);
			}

		}
		else
		{


			auto& colorAttachments = framebuffer.getColorAttachments();

			for (uint32_t i = 0; i < colorAttachments.size(); ++i)
			{
				const auto& colorAttachment = colorAttachments[i];

				VkRenderingAttachmentInfo vkRenderingColorAttachmentInfo{};

				vkRenderingColorAttachmentInfo.sType = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
				vkRenderingColorAttachmentInfo.imageView = (colorAttachment.isSwapchain) ? getVkImageView(colorAttachment.textureHandle) : vkImageViewSwapchain;
				vkRenderingColorAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
				vkRenderingColorAttachmentInfo.loadOp = toVkAttachmentLoadOp(colorAttachment.attachmentOperations.load);
				vkRenderingColorAttachmentInfo.storeOp = toVkAttachmentStoreOp(colorAttachment.attachmentOperations.store);
				vkRenderingColorAttachmentInfo.clearValue = { colorAttachment.clearValue.colour.x, colorAttachment.clearValue.colour.y, colorAttachment.clearValue.colour.z, colorAttachment.clearValue.colour.w };


				vulkanRenderingInfo.vkRenderingColorAttachmentInfos.pushBack(vkRenderingColorAttachmentInfo);
			}

		}



		if (framebuffer.hasDepth())
		{
			const auto& depthAttachment = framebuffer.getDepthAttachment();
			auto& vkRenderingDepthAttachmentInfo = vulkanRenderingInfo.vkRenderingDepthAttachmentInfo;

			vkRenderingDepthAttachmentInfo.sType  = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
			vkRenderingDepthAttachmentInfo.imageView = getVkImageView(depthAttachment.textureHandle);
			vkRenderingDepthAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
			vkRenderingDepthAttachmentInfo.loadOp = toVkAttachmentLoadOp(depthAttachment.attachmentOperations.load);
			vkRenderingDepthAttachmentInfo.storeOp = toVkAttachmentStoreOp(depthAttachment.attachmentOperations.store);
			vkRenderingDepthAttachmentInfo.clearValue.depthStencil.depth = depthAttachment.clearValue.depthStencil.depth;




			/*
			const auto& src = framebuffer.getDepthAttachment();
			VkRenderingAttachmentInfo& dst = vulkanRenderingInfo.depthAttachment;

			dst = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };

			dst.imageView = getVkImageView(src.image);

			dst.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;

			dst.loadOp = mapLoadOp(src.imageAttachmentOps.load);
			dst.storeOp = mapStoreOp(src.imageAttachmentOps.store);

			if (src.resolveImage.isValid())
			{
				dst.resolveImageView = getVkImageView(src.resolveImage);
				dst.resolveImageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
				dst.resolveMode = mapToResolveMode(src.resolveMode);
			}

			dst.clearValue.depthStencil.depth = src.clearValue.depthStencil.depth;
			*/

		}


		if (framebuffer.hasStencil())
		{
			const auto& stencilAttachment = framebuffer.getStencilAttachment();
			auto& vkRenderingAttachmentInfo = vulkanRenderingInfo.vkRenderingStencilAttachmentInfo;

			vkRenderingAttachmentInfo.sType =  VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO ;
			vkRenderingAttachmentInfo.imageView = getVkImageView(stencilAttachment.textureHandle);
			vkRenderingAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL;
			vkRenderingAttachmentInfo.loadOp = toVkAttachmentLoadOp(stencilAttachment.attachmentOperations.load);
			vkRenderingAttachmentInfo.storeOp = toVkAttachmentStoreOp(stencilAttachment.attachmentOperations.store);
			vkRenderingAttachmentInfo.clearValue.depthStencil.stencil = stencilAttachment.clearValue.depthStencil.stencil;


			/*
			const auto& src = framebuffer.getStencilAttachment();
			VkRenderingAttachmentInfo& dst = vulkanRenderingInfo.stencilAttachment;

			dst = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
			dst.imageView = getVkImageView(src.image);
			dst.imageLayout = VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL;
			dst.loadOp = mapLoadOp(src.imageAttachmentOps.load);
			dst.storeOp = mapStoreOp(src.imageAttachmentOps.store);


			if (src.resolveImage.isValid())
			{
				dst.resolveImageView = getVkImageView(src.resolveImage);
				dst.resolveImageLayout = VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL;
				dst.resolveMode = mapToResolveMode(src.resolveMode);
			}


			dst.clearValue.depthStencil.stencil = src.clearValue.depthStencil.stencil;

			*/
		}






		VkRenderingInfo& vkRenderingInfo = vulkanRenderingInfo.vkRenderingInfo;
		vkRenderingInfo = { VK_STRUCTURE_TYPE_RENDERING_INFO };

		vkRenderingInfo.renderArea = { {0, 0}, {framebuffer.getWidth(), framebuffer.getHeight()} };
		vkRenderingInfo.layerCount = 1;
		vkRenderingInfo.colorAttachmentCount = framebuffer.getColorAttachments().size();
		vkRenderingInfo.pColorAttachments = (vkRenderingInfo.colorAttachmentCount > 0) ? vulkanRenderingInfo.vkRenderingColorAttachmentInfos.data() : nullptr;

		vkRenderingInfo.pDepthAttachment = framebuffer.hasDepth() ? &vulkanRenderingInfo.vkRenderingDepthAttachmentInfo : nullptr;
		vkRenderingInfo.pStencilAttachment = framebuffer.hasStencil() ? &vulkanRenderingInfo.vkRenderingStencilAttachmentInfo : nullptr;



	}

}

