#pragma once
#include <cstdint>
#include <the-engine/rendering-system/types/resource.h>


namespace TheEngine::RenderingSystem
{


	enum class TextureFilter
	{
		NEAREST,
		LINEAR,

		NEAREST_MIPMAP_NEAREST,
		LINEAR_MIPMAP_NEAREST,

		NEAREST_MIPMAP_LINEAR,
		LINEAR_MIPMAP_LINEAR,

		UNKNWON
	};

	enum class TextureWrap
	{
		REPEAT,
		CLAMP_TO_EDGE,
		MIRRORED_REPEAT,
		UNKNOWN
	};


	struct SamplerCreateInfo
	{
		TextureFilter minFilter{ TextureFilter::LINEAR };
		TextureFilter magFilter{ TextureFilter::LINEAR };

		TextureWrap wrapS{ TextureWrap::REPEAT };
		TextureWrap wrapT{ TextureWrap::REPEAT };

		TextureWrap wrapR{ TextureWrap::REPEAT };





		bool operator==(const SamplerCreateInfo& other) const
		{
			return minFilter == other.minFilter &&
				magFilter == other.magFilter &&
				wrapS == other.wrapS &&
				wrapT == other.wrapT &&
				wrapR == other.wrapR;
		}

	};




	enum class TextureType
	{
		UNKNOWN,
		TEXTURE_1D,
		TEXTURE_2D,
		TEXTURE_3D,
		TEXTURE_CUBE_MAP,
		TEXTURE_2D_ARRAY,
		TEXTURE_CUBE_ARRAY
	};

	enum  TextureUsageFlags : uint32_t
	{
		IMAGE_USAGE_NONE = 0,


		IMAGE_USAGE_TRANSFER_SRC_BIT = 1 << 0,


		IMAGE_USAGE_TRANSFER_DST_BIT = 1 << 1,


		IMAGE_USAGE_SAMPLED_BIT = 1 << 2,


		IMAGE_USAGE_STORAGE_BIT = 1 << 3,


		IMAGE_USAGE_COLOR_ATTACHMENT_BIT = 1 << 4,


		IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT = 1 << 5,


		IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT = 1 << 6,


		IMAGE_USAGE_INPUT_ATTACHMENT_BIT = 1 << 7
	};


	inline TextureUsageFlags operator|(TextureUsageFlags a, TextureUsageFlags b) {
		return static_cast<TextureUsageFlags>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
	}


	inline TextureUsageFlags operator&(TextureUsageFlags a, TextureUsageFlags b) {
		return static_cast<TextureUsageFlags>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
	}


	inline TextureUsageFlags& operator|=(TextureUsageFlags& a, TextureUsageFlags b) {
		a = a | b;
		return a;
	}



	enum class SampleCountBit : uint32_t
	{
		SAMPLE_COUNT_1_BIT = 1 << 0,
		SAMPLE_COUNT_2_BIT = 1 << 1,
		SAMPLE_COUNT_4_BIT = 1 << 2,
		SAMPLE_COUNT_8_BIT = 1 << 3,
		SAMPLE_COUNT_16_BIT = 1 << 4,
		SAMPLE_COUNT_32_BIT = 1 << 5,
		SAMPLE_COUNT_64_BIT = 1 << 6
	};



	enum class TextureLayout : uint32_t
	{
		UNDEFINED = 0,           // Maps to VK_IMAGE_LAYOUT_UNDEFINED (Data is discarded/don't care)
		GENERAL,                 // Maps to VK_IMAGE_LAYOUT_GENERAL (Slow but supports everything) // Compute
		COLOR_ATTACHMENT,        // Maps to VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
		DEPTH_STENCIL,           // Maps to VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
		SHADER_READ_ONLY,        // Maps to VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL (Sampling)
		TRANSFER_SRC,            // Maps to VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL (Copy from)
		TRANSFER_DST,            // Maps to VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL (Copy to)
		PREINITIALIZED,          // Maps to VK_IMAGE_LAYOUT_PREINITIALIZED (For CPU-visible textures)
		PRESENT_SRC              // Maps to VK_IMAGE_LAYOUT_PRESENT_SRC_KHR (Swapchain display)
	};




	struct TextureDescription
	{
		uint32_t width{ 1 };
		uint32_t height{ 1 };
		uint32_t depth{ 1 };

		uint32_t mipLevelCount{ 1 };
		uint32_t arrayLayerCount{ 1 };

		ResourceFormat format{ ResourceFormat::RGBA8_UNORM };
		TextureType type{ TextureType::TEXTURE_2D };
		SampleCountBit sampleCount{ SampleCountBit::SAMPLE_COUNT_1_BIT };
		TextureUsageFlags usageFlags{ TextureUsageFlags::IMAGE_USAGE_NONE };
	};



	struct TextureCreateInfo
	{
		TextureDescription desc{};

		// Creation-only settings
		TextureLayout initialLayout{ TextureLayout::UNDEFINED };
		bool useSampler{ false };
		SamplerCreateInfo samplerCreateInfo{};
		bool makeBindless{ false };
	};




}