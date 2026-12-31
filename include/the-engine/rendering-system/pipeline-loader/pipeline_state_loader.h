#pragma once
#include <nlohmann/json.hpp>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>

namespace TheEngine::RenderingSystem
{


	//Stencil State
	void from_json(const nlohmann::json& j, StencilFaceState& s);


	//Depth/Stencil State
	void from_json(const nlohmann::json& j, DepthStencilState& s);

	//Rasterizer State
	void from_json(const nlohmann::json& j, RasterizerState& s);


	//Blend State
	void from_json(const nlohmann::json& j, ColorAttachmentBlendState& s);



	//The Master Config
	void from_json(const nlohmann::json& j, PipelineStateConfiguration& s);


}
