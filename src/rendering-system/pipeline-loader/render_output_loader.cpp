#include <the-engine/rendering-system/pipeline-loader/render_output_loader.h>
#include <the-engine/rendering-system/pipeline-loader/nlomann_enum_helpers.h>


namespace TheEngine::RenderingSystem
{
	using json = nlohmann::json;


	void from_json(const json& j, RenderTargetFormat& dest)
	{
		
		//f.colorFormat = j.value("colorFormat", ResourceFormat::RGBA8_UNORM);
		dest.colorFormat = j.at("colorFormat").get<ResourceFormat>();

		dest.scaleX = j.value("scaleX", 1.0f);
		dest.scaleY = j.value("scaleY", 1.0f);
		dest.sizeRelativeToWindow = j.value("sizeRelativeToWindow",true);
		dest.sampleCountBit = j.value("sampleCountBit", SampleCountBit::SAMPLE_COUNT_1_BIT);

	}


	void from_json(const json& j, ColorAttachmentBlendState& dest)
	{
	
		dest.blendEnable = j.at("blendEnable");//bool


		dest.srcColorBlendFactor = j.at("srcColorBlendFactor").get<BlendFactor>();
		dest.dstColorBlendFactor = j.at("dstColorBlendFactor").get<BlendFactor>();
		dest.colorBlendOp = j.at("colorBlendOp").get<BlendOp>();


		dest.srcAlphaBlendFactor = j.at("srcAlphaBlendFactor").get<BlendFactor>();
		dest.dstAlphaBlendFactor = j.at("dstAlphaBlendFactor").get<BlendFactor>();
		dest.alphaBlendOp = j.at("alphaBlendOp").get<BlendOp>();

		dest.colorWriteMask = j.at("colorWriteMask").get<ColorComponentFlags>();

	}





	//Full Output Config (The Framebuffer Layout)
	void from_json(const json& j, RenderOutputConfiguration& c)
	{

		if (j.contains("ColorAttachmentBlendState")) 
		{
		
			auto& dest = c.colorAttachmentBlendStates;
			const auto& src = j.at("ColorAttachmentBlendState").get<std::vector<ColorAttachmentBlendState>>();

			for (const auto& srcBlendAtt : src)
			{
				dest.pushBack(srcBlendAtt);
			}
		}

		if (j.contains("ColorAttachments"))
		{
			auto& dest = c.colorAttachments;
			const auto& src = j.at("ColorAttachments").get<std::vector<RenderTargetFormat>>();

			for (const auto& srcColorAtt : src)
			{
				dest.pushBack(srcColorAtt);
			}
		}

		if (j.contains("DepthStencilAttachment"))
		{
			 j.at("DepthStencilAttachment").get_to(c.depthStencilAttachment);
		}

		c.hasDepth = j.value("hasDepth", false);
		c.hasStencil = j.value("hasStencil", false);

	}



}