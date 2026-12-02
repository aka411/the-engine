#pragma once
#include <glm/ext/vector_float4.hpp>
#include <the-engine/rendering-system/types/rendering_system_handles.h>

namespace TheEngine::RenderingSystem
{


	enum class AttachmentLoadOp
	{
		LOAD,      // VK_ATTACHMENT_LOAD_OP_LOAD      -> Keep existing contents
		CLEAR,     // VK_ATTACHMENT_LOAD_OP_CLEAR     -> Clear to a specific color/value
		DONT_CARE  // VK_ATTACHMENT_LOAD_OP_DONT_CARE -> Contents are undefined/discarded
	};

	enum class AttachmentStoreOp
	{
		STORE,     // VK_ATTACHMENT_STORE_OP_STORE     -> Write results to memory
		DONT_CARE, // VK_ATTACHMENT_STORE_OP_DONT_CARE -> Contents are not needed after the pass
		NONE       // VK_ATTACHMENT_STORE_OP_NONE      -> (Vulkan 1.3+) No store operation
	};


	enum class AttachmentResolveMode
	{
		NONE,           // VK_RESOLVE_MODE_NONE            -> No resolve operation
		SAMPLE_ZERO,    // VK_RESOLVE_MODE_SAMPLE_ZERO_BIT -> Result is sample 0
		AVERAGE,        // VK_RESOLVE_MODE_AVERAGE_BIT     -> Result is the average of samples
		MIN,            // VK_RESOLVE_MODE_MIN_BIT         -> Result is the minimum of samples
		MAX             // VK_RESOLVE_MODE_MAX_BIT         -> Result is the maximum of samples
	};






	struct AttachmentOperations
	{
		AttachmentLoadOp load{ AttachmentLoadOp::DONT_CARE };
		AttachmentStoreOp store{ AttachmentStoreOp::STORE };
	};







	/*
	struct RenderAttachmentInfo
	{
		//The primary render target (MSAA buffer or single-sample image)
		TextureHandle image{};

		//The single-sample destination for MSAA resolve
		TextureHandle resolveImage{};
		bool resolveImageIsSwapchain{ false };

		AttachmentOperations imageAttachmentOps{};
		AttachmentOperations resolveImageAttachmentOps{};


		AttachmentResolveMode resolveMode{ AttachmentResolveMode::NONE };

		union
		{
			glm::vec4 colour;
			struct
			{
				float depth;
				uint32_t stencil;

			} depthStencil;

		} clearValue;
	};


	*/


















}