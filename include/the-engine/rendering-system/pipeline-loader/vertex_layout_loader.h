#pragma once
#include <nlohmann/json.hpp>
#include <the-engine/rendering-system/types/pipeline/vertex_layout.h>


namespace TheEngine::RenderingSystem
{
	void from_json(const nlohmann::json& j, VertexBufferBinding& b);
	void from_json(const nlohmann::json& j, VertexAttribute& a);
	void from_json(const nlohmann::json& j, VertexLayout& layout);
}
