#include <the-engine/rendering-system/pipeline-loader/vertex_layout_loader.h>
#include <the-engine/rendering-system/pipeline-loader/nlomann_enum_helpers.h>



namespace TheEngine::RenderingSystem
{



	using json = nlohmann::json;


	void from_json(const json& j, VertexBufferBinding& b)
	{
		b.binding = j.value("binding", 0);
		b.stride = j.value("stride", 0);
		b.isInstanced = j.value("isInstanced", false);
	}

	//Attribute Data
	void from_json(const json& j, VertexAttribute& a)
	{
		a.binding = j.value("binding", 0);
		a.location = j.value("location", 0);
		a.format = j.value("format", ResourceFormat::UNKNOWN);
		a.offset = j.value("offset", 0);
	}




	//The Layout Class 
	void from_json(const json& j, VertexLayout& layout)
	{
		//layout.clear();

		if (j.contains("VertexBufferBindings") && j.at("VertexBufferBindings").is_array()) {
			for (auto& element : j.at("VertexBufferBindings")) {
				 auto vertexBufferBinding = element.get<VertexBufferBinding>();
				layout.addBinding(vertexBufferBinding.binding, vertexBufferBinding.stride, vertexBufferBinding.isInstanced);
			}
		}

		if (j.contains("VertexAttributes") && j.at("VertexAttributes").is_array()) {
			for (auto& element : j.at("VertexAttributes")) {
				auto vertexAttribute = element.get<VertexAttribute>();
				layout.addAttribute(vertexAttribute.binding, vertexAttribute.location, vertexAttribute.format, vertexAttribute.offset);
			}
		}
	}









}