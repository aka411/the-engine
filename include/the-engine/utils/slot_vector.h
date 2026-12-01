#pragma once
#include <vector>
#include <limits>

template<typename T>
class SlotVector
{
private:

	using SlotIndex = size_t;

	static	constexpr size_t INVALID_SLOT_INDEX{ std::numeric_limits<std::size_t>::max() };

	std::vector<T> m_items;
	std::vector<size_t> m_freeSlots;


	SlotIndex getFreeSlot()
	{
		if (m_freeSlots.size() == 0)
		{
			return INVALID_SLOT_INDEX;
		}
		const auto freeSlotIndex = m_freeSlots.back();
		m_freeSlots.pop_back();
		return freeSlotIndex;
	}

	bool checkIfFree(const size_t index)
	{
		for (const auto freeSlot : m_freeSlots)
		{
			if (freeSlot == index) { return true; }
		}

		return false;
	}

	SlotIndex getNextValid(const size_t index)
	{
		assert(index + 1 < m_items.size() && "Invalid index");
		for (size_t i = index + 1; i < m_items.size();++i)
		{
			if (!checkIfFree(m_items))
			{
				return i;
			}
		}

		return INVALID_SLOT_INDEX;
	}

public:

	SlotVector() = default;


	size_t addItem(T&& item)
	{
		SlotIndex freeSlotIndex = getFreeSlot();

		if (freeSlotIndex != INVALID_SLOT_INDEX)
		{
			m_items[freeSlotIndex] = std::move(item);
			return freeSlotIndex;
		}
		else
		{
			SlotIndex newSlotIndex = m_items.size();
			m_items.push_back(std::move(item));
			return newSlotIndex;
		}


	}


	size_t addItem(T& item)
	{
		SlotIndex freeSlotIndex = getFreeSlot();

		if (freeSlotIndex != INVALID_SLOT_INDEX)
		{
			m_items[freeSlotIndex] = item;
			return freeSlotIndex;
		}
		else
		{
			SlotIndex newSlotIndex = m_items.size();
			m_items.push_back(item);
			return newSlotIndex;
		}


	}


	T& operator[](const size_t index)
	{
		return m_items[index];
	}

	const T& operator[](const size_t index) const
	{
		return m_items[index];
	}

	size_t size() const
	{
		return m_items.size();
	}



	void remove(const SlotIndex slotIndex)
	{
		//TODO :
	}




	/*
	const uint8_t size() const { return m_items.size(); }

	T* data() { return m_items.data(); }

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




		explicit IteratorBase(pointer ptr) : m_ptr(ptr) {}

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

	ConstIterator begin() const
	{
		return ConstIterator(m_array.data());
	}
	ConstIterator end()   const
	{
		return ConstIterator(m_array.data() + m_currentSize);
	}

	ConstIterator cbegin() const
	{
		return ConstIterator(m_array.data())
	}

	ConstIterator cend()   const
	{
		return ConstIterator(m_array.data() + m_currentSize);
	}
	*/
};