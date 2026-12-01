#pragma once
#include <glm/ext/vector_float4.hpp>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/framebuffer.h>
#include <the-engine/utils/stack_vector.h>

namespace TheEngine::RenderingSystem
{
	union ClearValue
	{
		glm::vec4 colour;
		struct
		{
			float depth;
			uint32_t stencil;

		} depthStencil;

	};


	struct RenderAttachmentInfo
	{
		TextureHandle textureHandle{};
		bool isSwapchain{ false };
		AttachmentOperations attachmentOperations{};
		ClearValue clearValue;
	};

	struct ResolveRenderAttachmentInfo
	{
		RenderAttachmentInfo renderAttachmentInfo{};
		AttachmentResolveMode attachmentResolveMode{ AttachmentResolveMode::NONE };

	};


	class Framebuffer
	{

	private:
		static const size_t MAX_NUMBER_OF_COLOR_ATTACHEMENTS{ 4 };//Roadmap 2022 profile ->8 , But vulkan 1.3 says 4


		StackVector<RenderAttachmentInfo, MAX_NUMBER_OF_COLOR_ATTACHEMENTS> m_renderAttachmentInfos;
		StackVector<ResolveRenderAttachmentInfo, MAX_NUMBER_OF_COLOR_ATTACHEMENTS> m_resolveRenderAttachmentInfos;


		RenderAttachmentInfo m_depthAttachment;
		RenderAttachmentInfo m_stencilAttachment;

		uint32_t m_width{ 0 };
		uint32_t m_height{ 0 };

		bool m_isMSAA{ false };

		bool m_hasDepth{ false };
		bool m_hasStencil{ false };
		bool m_isCombinedDS{ false };

	public:


		Framebuffer(const uint32_t width, const uint32_t height);

		uint32_t getWidth() const { return m_width; }
		uint32_t getHeight() const { return m_height; }

		void addColorAttachment(
			const TextureHandle textureHandle,
			const glm::vec4& colorClearValue,
			const AttachmentOperations attachmentOps);
		void setColorAttachmentAsSwapchain(
			const glm::vec4& colorClearValue,
			const AttachmentOperations attachmentOps);


		void addMultisampledColorTarget(
			const TextureHandle msaaBuffer,
			const TextureHandle resultTargetBuffer,
			const glm::vec4& colorClearValue);
		void addMultisampledColorTargetAsSwapchain(
			const TextureHandle msaaBuffer,
			const glm::vec4& colorClearValue);


		void addDepthAttachment(
			const TextureHandle textureHandle,
			const float depthClearValue,
			const AttachmentOperations attachmentOps);

	
		void addStencilAttachment(
			const TextureHandle textureHandle,
			const uint32_t stencilClearValue,
			const AttachmentOperations attachmentOps);
			
		void setCombinedDepthStencil(
			const TextureHandle textureHandle,
			float depthClearValue,
			const uint32_t stencilClearValue,
			const AttachmentOperations depthAttachmentOps,
			const AttachmentOperations stencilAttachmentOps
		);

		void addMultisampledDepthTargetTransient(
			const TextureHandle msaaDepthBuffer,
			float depthClearValue,
			const AttachmentOperations depthOps,
			AttachmentResolveMode resolveMode);

		void addMultisampledDepthStencilTargetTransient(
			const TextureHandle msaaDepthBuffer,
			float depthClearValue,
			uint32_t stencilClearValue,
			const AttachmentOperations depthOps,
			const AttachmentOperations stencilOps,
			const AttachmentResolveMode resolveMode);






		const StackVector<RenderAttachmentInfo, MAX_NUMBER_OF_COLOR_ATTACHEMENTS>& getColorAttachments() const { return m_renderAttachmentInfos; }
		const StackVector<ResolveRenderAttachmentInfo, MAX_NUMBER_OF_COLOR_ATTACHEMENTS>& getResolveAttachments() const { return m_resolveRenderAttachmentInfos; }

		const RenderAttachmentInfo& getDepthAttachment() const { return m_depthAttachment; }
		const RenderAttachmentInfo& getStencilAttachment() const { return m_stencilAttachment; }


		bool hasDepth() const { return m_hasDepth; }
		bool hasStencil() const { return m_hasStencil; }
		bool isCombinedDepthStencil() const { return m_isCombinedDS; }

		bool enabledMSAA() const { return m_isMSAA; }
		bool validateFramebuffer() const;


	};


}