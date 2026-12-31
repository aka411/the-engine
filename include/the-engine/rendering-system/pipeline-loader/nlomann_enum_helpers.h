#pragma once

#include <nlohmann/json.hpp>
#include <the-engine/rendering-system/types/resource.h>
#include <the-engine/rendering-system/types/pipeline/pipeline_data_structures.h>
#include <the-engine/rendering-system/types/texture.h>

namespace TheEngine::RenderingSystem
{

	using json = nlohmann::json;


	NLOHMANN_JSON_SERIALIZE_ENUM(ResourceFormat, {
		{ResourceFormat::UNKNOWN, "UNKNOWN"},

		// Standard Unorm Formats
		{ResourceFormat::R8_UNORM, "R8_UNORM"},
		{ResourceFormat::RG8_UNORM, "RG8_UNORM"},
		{ResourceFormat::RGBA8_UNORM, "RGBA8_UNORM"},
		{ResourceFormat::BGRA8_UNORM, "BGRA8_UNORM"},

		//  Floats for Attributes
		{ResourceFormat::RG32_FLOAT, "RG32_FLOAT"},
		{ResourceFormat::RGB32_FLOAT, "RGB32_FLOAT"},

		// SRGB Formats
		{ResourceFormat::RGBA8_SRGB, "RGBA8_SRGB"},

		// Floating Point Formats (HDR)
		{ResourceFormat::R16_FLOAT, "R16_FLOAT"},
		{ResourceFormat::RG16_FLOAT, "RG16_FLOAT"},
		{ResourceFormat::RGBA16_FLOAT, "RGBA16_FLOAT"},
		{ResourceFormat::R32_FLOAT, "R32_FLOAT"},
		{ResourceFormat::RGBA32_FLOAT, "RGBA32_FLOAT"},

		// Special Packed Formats
		{ResourceFormat::R11G11B10_FLOAT, "R11G11B10_FLOAT"},
		{ResourceFormat::RGB10A2_UNORM, "RGB10A2_UNORM"},

		// Integer Formats
		{ResourceFormat::R16_UINT, "R16_UINT" },
		{ResourceFormat::R32_UINT, "R32_UINT"},
		{ResourceFormat::RGBA32_UINT, "RGBA32_UINT"},

		// Depth and Stencil
		{ResourceFormat::D16_UNORM, "D16_UNORM"},
		{ResourceFormat::D32_FLOAT, "D32_FLOAT"},
		{ResourceFormat::D24_S8_UINT, "D24_S8_UINT"},
		{ResourceFormat::D32_S8_FLOAT, "D32_S8_FLOAT"}
		})

}

namespace TheEngine::RenderingSystem
{
	using json = nlohmann::json;


	NLOHMANN_JSON_SERIALIZE_ENUM(CullMode, {
		{CullMode::NONE, "NONE"},
		{CullMode::FRONT, "FRONT"},
		{CullMode::BACK, "BACK"},
		{CullMode::FRONT_AND_BACK, "FRONT_AND_BACK"}
		})

		NLOHMANN_JSON_SERIALIZE_ENUM(FillMode, {
			{FillMode::SOLID, "SOLID"},
			{FillMode::WIREFRAME, "WIREFRAME"},
			{FillMode::POINT, "POINT"}
			})

		NLOHMANN_JSON_SERIALIZE_ENUM(FrontFace, {
			{FrontFace::CLOCKWISE, "CLOCKWISE"},
			{FrontFace::COUNTER_CLOCKWISE, "COUNTER_CLOCKWISE"}
			})

		NLOHMANN_JSON_SERIALIZE_ENUM(CompareOp, {
			{CompareOp::NEVER, "NEVER"},
			{CompareOp::LESS, "LESS"},
			{CompareOp::EQUAL, "EQUAL"},
			{CompareOp::LESS_OR_EQUAL, "LESS_OR_EQUAL"},
			{CompareOp::GREATER, "GREATER"},
			{CompareOp::NOT_EQUAL, "NOT_EQUAL"},
			{CompareOp::GREATER_OR_EQUAL, "GREATER_OR_EQUAL"},
			{CompareOp::ALWAYS, "ALWAYS"}
			})



		NLOHMANN_JSON_SERIALIZE_ENUM(StencilOp, {
			{StencilOp::KEEP, "KEEP"},
			{StencilOp::ZERO, "ZERO"},
			{StencilOp::REPLACE, "REPLACE"},
			{StencilOp::INCREMENT_AND_CLAMP, "INCREMENT_AND_CLAMP"},
			{StencilOp::DECREMENT_AND_CLAMP, "DECREMENT_AND_CLAMP"},
			{StencilOp::INVERT, "INVERT"},
			{StencilOp::INCREMENT_AND_WRAP, "INCREMENT_AND_WRAP"},
			{StencilOp::DECREMENT_AND_WRAP, "DECREMENT_AND_WRAP"}
			})

		NLOHMANN_JSON_SERIALIZE_ENUM(BlendFactor, {
			{BlendFactor::ZERO, "ZERO"},
			{BlendFactor::ONE, "ONE"},
			{BlendFactor::SRC_COLOR, "SRC_COLOR"},
			{BlendFactor::ONE_MINUS_SRC_COLOR, "ONE_MINUS_SRC_COLOR"},
			{BlendFactor::DST_COLOR, "DST_COLOR"},
			{BlendFactor::ONE_MINUS_DST_COLOR, "ONE_MINUS_DST_COLOR"},
			{BlendFactor::SRC_ALPHA, "SRC_ALPHA"},
			{BlendFactor::ONE_MINUS_SRC_ALPHA, "ONE_MINUS_SRC_ALPHA"}
			})


		NLOHMANN_JSON_SERIALIZE_ENUM(BlendOp, {
	{BlendOp::ADD, "ADD"},
	{BlendOp::SUBTRACT, "SUBTRACT"},
	{BlendOp::REVERSE_SUBTRACT, "REVERSE_SUBTRACT"},
	{BlendOp::MIN, "MIN"},
	{BlendOp::MAX, "MAX"}
		})



		NLOHMANN_JSON_SERIALIZE_ENUM(ColorComponentFlags, {
			{ColorComponentFlags::NONE, "NONE"},
			{ColorComponentFlags::R,    "R"},
			{ColorComponentFlags::G,    "G"},
			{ColorComponentFlags::B,    "B"},
			{ColorComponentFlags::A,    "A"},
			{ColorComponentFlags::ALL,  "ALL"}
			})

		NLOHMANN_JSON_SERIALIZE_ENUM(PrimitiveTopology, {
			{PrimitiveTopology::POINTS, "POINTS"},
			{PrimitiveTopology::LINES, "LINES"},
			{PrimitiveTopology::TRIANGLES, "TRIANGLES"},
			{PrimitiveTopology::TRIANGLE_STRIP, "TRIANGLE_STRIP"}
			})


		NLOHMANN_JSON_SERIALIZE_ENUM(SampleCountBit, {
	{ SampleCountBit::SAMPLE_COUNT_1_BIT,  "SAMPLE_COUNT_1_BIT"  },
	{ SampleCountBit::SAMPLE_COUNT_2_BIT,  "SAMPLE_COUNT_2_BIT"  },
	{ SampleCountBit::SAMPLE_COUNT_4_BIT,  "SAMPLE_COUNT_4_BIT"  },
	{ SampleCountBit::SAMPLE_COUNT_8_BIT,  "SAMPLE_COUNT_8_BIT"  },
	{ SampleCountBit::SAMPLE_COUNT_16_BIT, "SAMPLE_COUNT_16_BIT" },
	{ SampleCountBit::SAMPLE_COUNT_32_BIT, "SAMPLE_COUNT_32_BIT" },
	{ SampleCountBit::SAMPLE_COUNT_64_BIT, "SAMPLE_COUNT_64_BIT" }
			})


}