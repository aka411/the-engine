#pragma once
#include <nlohmann/json.hpp>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>

namespace TheEngine::RenderingSystem
{
	void from_json(const nlohmann::json& j, RenderTargetFormat& f);
	void from_json(const nlohmann::json& j, RenderOutputConfiguration& c);
}