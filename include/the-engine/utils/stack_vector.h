#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cassert>

template<typename T, size_t Capacity>
class StackVector
{
private:

	std::array<T, Capacity> m_array;
	uint8_t m_currentSize{ 0 };

public:

	StackVector()
	{
		static_assert(Capacity < 256 && "Max stack allocation capacity exceeded");
	}


	void pushBack(T item)
	{
		assert(m_currentSize < Capacity && "Out Of Bounds Write");
		m_array[m_currentSize++] = item;
	}



	void emplaceBack()
	{
		assert(false);
	}

	T& operator[](const size_t i)
	{
		assert(i < m_currentSize);

		return m_array[i];
	}

	const T& operator[](const size_t i)const
	{
		assert(i < m_currentSize);

		return m_array[i];
	}


	const uint8_t size() const { return m_currentSize; }

	T* data() { return m_array.data(); }

	template<bool IsConst>
	class IteratorBase
	{
		using iterator_category = std::forward_iterator_tag;
		using difference_type = std::ptrdiff_t;

		using value_type = std::conditional_t<IsConst, const T, T>;
		using pointer = std::conditional_t<IsConst, const T*, T*>;
		using reference = std::conditional_t<IsConst, const T&, T&>;

	private:
		pointer m_ptr{ nullptr };
	public:




		explicit IteratorBase(pointer ptr) : m_ptr(ptr){}

		reference operator*() const { return *m_ptr; }
		pointer operator->() { return m_ptr; }

		// Prefix increment
		IteratorBase& operator++() { m_ptr++; return *this; }

		// Postfix increment
		IteratorBase operator++(int) { Iterator tmp = *this; ++(*this); return tmp; }

		friend bool operator== (const IteratorBase& a, const IteratorBase& b) { return a.m_ptr == b.m_ptr; };
		friend bool operator!= (const IteratorBase& a, const IteratorBase& b) { return a.m_ptr != b.m_ptr; };

	};

	using Iterator = IteratorBase<false>;
	using ConstIterator = IteratorBase<true>;

	Iterator begin() { return Iterator(m_array.data()); }
	Iterator end() { return Iterator(m_array.data() + m_currentSize); }

	ConstIterator begin() const { return ConstIterator(m_array.data()); }
	ConstIterator end()   const { return ConstIterator(m_array.data() + m_currentSize); }

	ConstIterator cbegin() const { return ConstIterator(m_array.data()); }
	ConstIterator cend()   const { return ConstIterator(m_array.data() + m_currentSize); }
};