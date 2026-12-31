#include <the-engine/rendering-system/rhi/framebuffer.h>

namespace TheEngine::RenderingSystem
{

	Framebuffer::Framebuffer(const uint32_t width, const uint32_t height):
		m_width(width),
		m_height(height)
	{

	}


	void Framebuffer::addColorAttachment(
		const TextureHandle textureHandle,
		const glm::vec4& colorClearValue,
		const AttachmentOperations attachmentOps)
	{

		assert(m_isMSAA == false && "All targets need to be multisampled");

		RenderAttachmentInfo renderAttachmentInfo{};
		renderAttachmentInfo.textureHandle = textureHandle;
		renderAttachmentInfo.attachmentOperations = attachmentOps;
		renderAttachmentInfo.clearValue.colour = colorClearValue;

		m_renderAttachmentInfos.pushBack(renderAttachmentInfo);
	}


	void Framebuffer::setColorAttachmentAsSwapchain(
		const glm::vec4& colorClearValue,
		const AttachmentOperations attachmentOps)
	{

		assert(m_isMSAA == false && "All targets need to be multisampled");

		RenderAttachmentInfo renderAttachmentInfo{};
		renderAttachmentInfo.isSwapchain = true;
		renderAttachmentInfo.attachmentOperations = attachmentOps;
		renderAttachmentInfo.clearValue.colour = colorClearValue;

		m_renderAttachmentInfos.pushBack(renderAttachmentInfo);
	}


	void Framebuffer::addMultisampledColorTarget(
		const TextureHandle msaaBuffer,
		const TextureHandle resultTargetBuffer,
		const glm::vec4& colorClearValue)
	{
		m_isMSAA = true;


		RenderAttachmentInfo renderAttachmentInfo{};
		renderAttachmentInfo.textureHandle = msaaBuffer;
		renderAttachmentInfo.clearValue.colour = colorClearValue;
		renderAttachmentInfo.attachmentOperations = { AttachmentLoadOp::CLEAR, AttachmentStoreOp::DONT_CARE };

		m_renderAttachmentInfos.pushBack(renderAttachmentInfo);



		ResolveRenderAttachmentInfo resolveRenderAttachmentInfo{};
		resolveRenderAttachmentInfo.renderAttachmentInfo.textureHandle = resultTargetBuffer;
		resolveRenderAttachmentInfo.renderAttachmentInfo.attachmentOperations = { AttachmentLoadOp::DONT_CARE, AttachmentStoreOp::STORE };
		resolveRenderAttachmentInfo.attachmentResolveMode = AttachmentResolveMode::AVERAGE;

		m_resolveRenderAttachmentInfos.pushBack(resolveRenderAttachmentInfo);

	}

	void Framebuffer::addMultisampledColorTargetAsSwapchain(
		const TextureHandle msaaBuffer,
		const glm::vec4& colorClearValue)
	{
		m_isMSAA = true;

		RenderAttachmentInfo renderAttachmentInfo{};
		renderAttachmentInfo.textureHandle = msaaBuffer;
		renderAttachmentInfo.clearValue.colour = colorClearValue;
		renderAttachmentInfo.attachmentOperations = { AttachmentLoadOp::CLEAR, AttachmentStoreOp::DONT_CARE };

		m_renderAttachmentInfos.pushBack(renderAttachmentInfo);

		ResolveRenderAttachmentInfo resolveRenderAttachmentInfo{};
		resolveRenderAttachmentInfo.renderAttachmentInfo.isSwapchain = true;
		resolveRenderAttachmentInfo.renderAttachmentInfo.attachmentOperations = { AttachmentLoadOp::DONT_CARE, AttachmentStoreOp::STORE };
		resolveRenderAttachmentInfo.attachmentResolveMode = AttachmentResolveMode::AVERAGE;

		m_resolveRenderAttachmentInfos.pushBack(resolveRenderAttachmentInfo);
	}


	void Framebuffer::addDepthAttachment(
		const TextureHandle textureHandle,
		const float depthClearValue,
		const AttachmentOperations attachmentOps)
	{
		m_hasDepth = true;
		m_isCombinedDS = false;

		m_depthAttachment.textureHandle = textureHandle;
		m_depthAttachment.attachmentOperations = attachmentOps;
		m_depthAttachment.clearValue.depthStencil.depth = depthClearValue;
	}

	
	void Framebuffer::addStencilAttachment(
		const TextureHandle textureHandle,
		const uint32_t stencilClearValue,
		const AttachmentOperations attachmentOps)
	{
		m_hasStencil = true;
		m_isCombinedDS = false;

		m_stencilAttachment.textureHandle = textureHandle;
		m_stencilAttachment.attachmentOperations = attachmentOps;
		m_stencilAttachment.clearValue.depthStencil.stencil = stencilClearValue;

	}
	

	void Framebuffer::setCombinedDepthStencil(
		const TextureHandle textureHandle,
		float depthClearValue,
		const uint32_t stencilClearValue,
		const AttachmentOperations depthAttachmentOps,
		const AttachmentOperations stencilAttachmentOps
	)
	{
		m_hasDepth = true;
		m_hasStencil = true;
		m_isCombinedDS = true;


		m_depthAttachment.textureHandle = textureHandle;
		m_depthAttachment.attachmentOperations= depthAttachmentOps;

		m_depthAttachment.clearValue.depthStencil.depth = depthClearValue;

		m_stencilAttachment.textureHandle = textureHandle;
		m_stencilAttachment.attachmentOperations = stencilAttachmentOps;
		m_stencilAttachment.clearValue.depthStencil.stencil = stencilClearValue;

	}

	void Framebuffer::addMultisampledDepthTargetTransient(
		const TextureHandle msaaDepthBuffer,
		float depthClearValue,
		const AttachmentOperations depthOps,
		AttachmentResolveMode resolveMode)
	{
		m_isMSAA = true;
		m_depthAttachment.textureHandle = msaaDepthBuffer;
		// m_depthAttachment.resolveImage;
		m_depthAttachment.attachmentOperations = depthOps;
		m_depthAttachment.clearValue.depthStencil.depth = depthClearValue;
		//m_depthAttachment. = resolveMode;


		m_hasDepth = true;
		m_hasStencil = false;
		m_isCombinedDS = false;

		m_isMSAA = true;
	}

	void Framebuffer::addMultisampledDepthStencilTargetTransient(
		const TextureHandle msaaDepthBuffer,
		float depthClearValue,
		uint32_t stencilClearValue,
		const AttachmentOperations depthOps,
		const AttachmentOperations stencilOps,
		const AttachmentResolveMode resolveMode)
	{
		m_isMSAA = true;
		m_depthAttachment.textureHandle = msaaDepthBuffer;
		//m_depthAttachment.resolveImage;
		m_depthAttachment.attachmentOperations = depthOps;
		m_depthAttachment.clearValue.depthStencil.depth = depthClearValue;
		//m_depthAttachment. = resolveMode;


		m_stencilAttachment.textureHandle = msaaDepthBuffer;
		m_stencilAttachment.attachmentOperations = stencilOps;
		m_stencilAttachment.clearValue.depthStencil.stencil = stencilClearValue;

		m_hasDepth = true;
		m_hasStencil = true;
		m_isCombinedDS = true;

		m_isMSAA = true;
	}


	bool Framebuffer::validateFramebuffer() const
	{
		assert(false && "TODO");
		return false;
	}
}