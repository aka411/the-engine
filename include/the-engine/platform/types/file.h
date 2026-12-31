#pragma once
#include <vector>
#include <cstddef>

namespace TheEngine::Platform
{


	class File
	{

	private:

		std::vector<std::byte> m_buffer;   

	public:

		File() = default;


		static File createFromPointer(const std::byte* dataPtr, const size_t size);
		static File createFromBuffer(std::vector<std::byte>&& buffer);
	

		const size_t size() const;

		std::byte* data();
		std::byte* begin();
		std::byte* end();

		const std::byte* data() const;
		const std::byte* begin() const;
		const std::byte* end() const;
	};




}