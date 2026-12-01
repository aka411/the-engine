#pragma once
#include <cstdint>

namespace TheEngine::RenderingSystem
{

	enum class PrimitiveTopology
	{
		NONE,
		TRIANGLES,
		LINES,
		POINTS,
		TRIANGLE_STRIP
	};

	enum class CullMode
	{
		NONE,
		BACK,
		FRONT,
		FRONT_AND_BACK
	};


	enum class FrontFace
	{
		CLOCKWISE,
		COUNTER_CLOCKWISE
	};

	enum class CompareOp
	{
		NEVER,
		LESS,
		EQUAL,
		LESS_OR_EQUAL,
		GREATER,
		NOT_EQUAL,
		GREATER_OR_EQUAL,
		ALWAYS
	};

	enum class FillMode
	{
		SOLID,
		WIREFRAME,
		POINT
	};

	enum class BlendFactor
	{
		ZERO,
		ONE,
		SRC_COLOR,
		ONE_MINUS_SRC_COLOR,
		DST_COLOR,
		ONE_MINUS_DST_COLOR,
		SRC_ALPHA,
		ONE_MINUS_SRC_ALPHA,
		DST_ALPHA,
		ONE_MINUS_DST_ALPHA
	};

	enum class BlendOp
	{
		ADD,
		SUBTRACT,
		REVERSE_SUBTRACT,
		MIN,
		MAX
	};

	enum class ColorComponentFlags : uint8_t
	{

		NONE = 0,
		R = 1 << 0,
		G = 1 << 1,
		B = 1 << 2,
		A = 1 << 3,
		ALL = R | G | B | A


	};

	enum class StencilOp
	{
		KEEP,
		ZERO,
		REPLACE,
		INCREMENT_AND_CLAMP,
		DECREMENT_AND_CLAMP,
		INVERT,
		INCREMENT_AND_WRAP,
		DECREMENT_AND_WRAP
	};

	enum class ShaderStageFlagBit : uint32_t
	{
		NONE = 0,
		VERTEX = 1 << 0,
		FRAGMENT = 1 << 1,
		COMPUTE = 1 << 2,
		GEOMETRY = 1 << 3,
		TESSELLATION_CONTROL = 1 << 4,
		TESSELLATION_EVALUATION = 1 << 5,


		ALL_GRAPHICS = VERTEX | FRAGMENT | GEOMETRY,

		//ALL = 0xFFFFFFFF
	};


	class ShaderStageFlags
	{
	private:
		uint32_t m_flags{ 0 };
	public:

		constexpr ShaderStageFlags() = default;
		constexpr ShaderStageFlags(const ShaderStageFlagBit shaderStageFlagBit) :m_flags{ static_cast<uint32_t>(shaderStageFlagBit) } {}
		constexpr ShaderStageFlags(const ShaderStageFlags& shaderStageFlags) : m_flags{ shaderStageFlags.m_flags } {}

		constexpr ShaderStageFlags operator|=(const ShaderStageFlagBit shaderStageFlagBit)
		{
			m_flags |= (static_cast<uint32_t>(shaderStageFlagBit));
			return ShaderStageFlags(*this);
		}


		constexpr bool hasBit(const ShaderStageFlagBit shaderStageFlagBit) const
		{
			return m_flags & static_cast<uint32_t>(shaderStageFlagBit);
		}
	};



}