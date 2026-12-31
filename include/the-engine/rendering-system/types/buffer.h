#pragma once
#include <bitset>

namespace TheEngine::RenderingSystem
{

	enum class GPUMemoryArchitecture
	{
		UMA,		//Unified Memory Architecture
		DISCRETE

	};






	enum class BufferUsageBit : uint16_t
	{

		TRANSFER_SRC_BIT = 1 << 0, // Staging source
		TRANSFER_DST_BIT = 1 << 1, // Staging destination
		UNIFORM_BUFFER_BIT = 1 << 2, // UBO
		STORAGE_BUFFER_BIT = 1 << 3, // SSBO 
		VERTEX_BUFFER_BIT = 1 << 4,
		INDEX_BUFFER_BIT = 1 << 5,
		INDIRECT_BUFFER_BIT = 1 << 6,

		DEVICE_ADDRESS_BIT = 1 << 7 
	};
	class BufferUsage
	{
	private:
		uint16_t m_flags{ 0};
	public:

		constexpr BufferUsage() = default;
		constexpr BufferUsage(const BufferUsageBit bufferUsageBit) :m_flags{ static_cast<uint16_t>(bufferUsageBit) } {}
		constexpr BufferUsage(const BufferUsage& bufferUsage) : m_flags{ bufferUsage.m_flags} {}

		constexpr BufferUsage operator|=(const BufferUsageBit bufferUsageBit)
		{
			m_flags |= (static_cast<uint32_t>(bufferUsageBit));

			return BufferUsage(*this);
		}



		constexpr BufferUsage& set(const BufferUsageBit bufferUsageBit) noexcept
		{
			m_flags |= (static_cast<uint32_t>(bufferUsageBit));
			return *this;
		}

		constexpr bool hasBit(const BufferUsageBit bufferUsageBit) const
		{
			return m_flags & static_cast<uint32_t>(bufferUsageBit);
		}

	};

	
	inline constexpr BufferUsage operator|(BufferUsageBit lhs, BufferUsageBit rhs) noexcept
	{
		using Underlying = std::underlying_type_t<BufferUsageBit>;
		return static_cast<BufferUsage>(
			static_cast<BufferUsageBit>(static_cast<Underlying>(lhs) | static_cast<Underlying>(rhs))
			);
	}
	


	enum class MemoryPropertyBit : uint32_t
	{
		DEVICE_LOCAL_BIT = 1 << 0,
		HOST_VISIBLE_BIT = 1 << 1,
		HOST_COHERENT_BIT = 1 << 2, 
		HOST_CACHED_BIT = 1 << 3
	};


	class MemoryPropertyFlags
	{
	private:
		uint8_t m_flags{ 0 };
	public:

		constexpr MemoryPropertyFlags() = default;
		constexpr MemoryPropertyFlags(const MemoryPropertyBit memoryPropertyBit) :m_flags{ static_cast<uint8_t>(memoryPropertyBit) } {}
		constexpr MemoryPropertyFlags(const MemoryPropertyFlags& memoryPropertyFlags) : m_flags{ memoryPropertyFlags.m_flags } {}

		constexpr MemoryPropertyFlags operator|=(const MemoryPropertyBit memoryPropertyBit)
		{
			m_flags |= (static_cast<uint8_t>(memoryPropertyBit));
			return MemoryPropertyFlags(*this);
		}



		constexpr bool hasBit(const MemoryPropertyBit memoryPropertyBit) const
		{
			return m_flags & static_cast<uint8_t>(memoryPropertyBit);
		}
	};

	inline constexpr MemoryPropertyFlags operator|(MemoryPropertyBit lhs, MemoryPropertyBit rhs) noexcept
	{
		using Underlying = std::underlying_type_t<MemoryPropertyBit>;
		return static_cast<MemoryPropertyFlags>(
			static_cast<MemoryPropertyBit>(static_cast<Underlying>(lhs) | static_cast<Underlying>(rhs))
			);
	}



	struct BufferCreateInfo
	{
		size_t size{0};
		BufferUsage bufferUsage{};
		MemoryPropertyFlags memoryPropertyFlags{};
	};



}