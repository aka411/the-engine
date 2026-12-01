#pragma once
#include <cstdint>
#include <limits>


namespace TheEngine::RenderingSystem
{


	constexpr uint64_t INVALID_RESOURCE_ID = std::numeric_limits<uint64_t>::max();


	template <typename Tag>
	struct ResourceHandle
	{
		uint64_t id{ INVALID_RESOURCE_ID };


		ResourceHandle() = default;
		explicit ResourceHandle(const uint64_t idIn) : id(idIn) {}

		bool isValid() const { return id != INVALID_RESOURCE_ID; }


		bool operator==(const ResourceHandle& other) const { return id == other.id; }
		bool operator!=(const ResourceHandle& other) const { return !(*this == other); }
	};


	using TextureHandle = ResourceHandle<struct TextureTag>;
	using BufferHandle = ResourceHandle<struct BufferTag>;
	using ShaderHandle = ResourceHandle<struct ShaderTag>;
	using PipelineHandle = ResourceHandle<struct PipelineTag>;

}