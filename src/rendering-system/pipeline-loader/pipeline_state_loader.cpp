#include <the-engine/rendering-system/pipeline-loader/pipeline_state_loader.h>
#include <the-engine/rendering-system/pipeline-loader/nlomann_enum_helpers.h>


namespace TheEngine::RenderingSystem
{


	void from_json(const json& j, StencilFaceState& s)
	{

		s.failOp = j.value("failOp", StencilOp::KEEP);
		s.passOp = j.value("passOp", StencilOp::KEEP);
		s.depthFailOp = j.value("depthFailOp", StencilOp::KEEP);
		s.compareOp = j.value("compareOp", CompareOp::ALWAYS);
		s.compareMask = j.value("compareMask", 0xFF);
		s.writeMask = j.value("writeMask", 0xFF);
		s.reference = j.value("reference", 0);
	}


	void from_json(const json& j, DepthStencilState& s)
	{
		s.depthTestEnable = j.value("depthTestEnable", true);
		s.depthWriteEnable = j.value("depthWriteEnable", true);
		s.depthCompareOp = j.value("depthCompareOp", CompareOp::LESS);
		s.stencilTestEnable = j.value("stencilTestEnable", false);
		if (j.contains("stencilFront")) j.at("stencilFront").get_to(s.stencilFront);
		if (j.contains("stencilBack"))  j.at("stencilBack").get_to(s.stencilBack);
	}


	void from_json(const json& j, RasterizerState& s)
	{
		s.cullMode = j.value("cullMode", CullMode::BACK);
		s.fillMode = j.value("fillMode", FillMode::SOLID);
		s.frontFace = j.value("frontFace", FrontFace::CLOCKWISE);
		s.lineWidth = j.value("lineWidth", 1.0f);
		s.depthBiasEnable = j.value("depthBiasEnable", false);
		s.depthBiasConstant = j.value("depthBiasConstant", 0.0f);
		s.depthBiasSlopeFactor = j.value("depthBiasSlopeFactor", 0.0f);
		s.depthBiasClamp = j.value("depthBiasClamp", 0.0f);

	}

	/*
	void from_json(const nlohmann::json& j, ColorAttachmentBlendState& s)
	{
		s.blendEnable = j.value("blendEnable", false);


		s.srcColorBlendFactor = j.value("srcColorFactor", BlendFactor::ONE);
		s.dstColorBlendFactor = j.value("dstColorFactor", BlendFactor::ZERO);
		s.colorBlendOp = j.value("colorBlendOp", BlendOp::ADD);
		s.srcAlphaBlendFactor = j.value("srcAlphaFactor", BlendFactor::ONE);
		s.dstAlphaBlendFactor = j.value("dstAlphaFactor", BlendFactor::ZERO);
		s.alphaBlendOp = j.value("alphaBlendOp", BlendOp::ADD);
		s.colorWriteMask = j.value("colorWriteMask", ColorComponentFlags::ALL);

		if (j.contains("colorWriteMask"))
		{
			auto val = j.at("colorWriteMask");
		}

	}
	*/

	void from_json(const json& j, MultisampleState& s)
	{

		s.alphaToCoverageEnable = j.value("alphaToCoverageEnable", false);
		s.alphaToOneEnable = j.value("alphaToOneEnable", false);
		s.minSampleShading = j.value("minSampleShading", 1.0f);
		s.sampleShadingEnable = j.value("sampleShadingEnable", false);
		s.sampleCountBit = j.value("sampleCountBit", SampleCountBit::SAMPLE_COUNT_1_BIT);
	}




	//The Master Config
	void from_json(const json& j, PipelineStateConfiguration& s)
	{

		if (j.contains("RasterizerState"))
		{
			j.at("RasterizerState").get_to(s.rasterizerState);
		}

		if (j.contains("DepthStencilState"))
		{
			j.at("DepthStencilState").get_to(s.depthStencilState);
		}
		

		if (j.contains("MultisampleState"))
		{
			j.at("MultisampleState").get_to(s.multisampleState);
		}


		s.topology = j.value("Topology", PrimitiveTopology::TRIANGLES);
	
	}

}

