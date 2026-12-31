#pragma once
#include <vector>
#include <limits>
#include <cassert>

template<typename T>
class SlotVector
{
private:
	friend class IteratorBase;
	using SlotIndex = size_t;

	static	constexpr size_t INVALID_SLOT_INDEX{ std::numeric_limits<std::size_t>::max() };

	std::vector<T> m_items;
	std::vector<bool> m_filledStatus;



	SlotIndex getFreeSlot()
	{

		for (size_t i = 0; i < m_filledStatus.size(); ++i)
		{
			if (m_filledStatus[i] == false)
			{
				return i;
			}
		}

		return INVALID_SLOT_INDEX;
	}

	bool checkIfFree(const size_t index)
	{

		if (m_filledStatus[index] == true)
		{
			return false;
		}

		return true;
	}

	SlotIndex getNextValid(const size_t index)
	{
		assert(index + 1 < m_items.size() && "Invalid index");
		for (size_t i = index + 1; i < m_items.size();++i)
		{
			if (!checkIfFree(index))
			{
				return i;
			}
		}

		return INVALID_SLOT_INDEX;
	}


	SlotIndex getFirstValidIndex() const
	{
		for (size_t i = 0; i < m_filledStatus.size(); ++i)
		{
			if (m_filledStatus[i] == false)
			{
				return i;
			}
		}

		return INVALID_SLOT_INDEX;
	}

	SlotIndex getLastValidIndex() const
	{
		for (int64_t i = m_filledStatus.size() - 1; i > 0; --i)
		{
			if (m_filledStatus[i] == false)
			{
				return i;
			}
		}

		return INVALID_SLOT_INDEX;
	}

	bool checkIfFilled(const SlotIndex index) const
	{
		return m_filledStatus[index];
	}



public:

	SlotVector() = default;



	size_t addItem(T&& item)
	{
		SlotIndex freeSlotIndex = getFreeSlot();

		if (freeSlotIndex != INVALID_SLOT_INDEX)
		{
			m_items[freeSlotIndex] = std::move(item);
			m_filledStatus[freeSlotIndex] = true;
			return freeSlotIndex;
		}
		else
		{
			SlotIndex newSlotIndex = m_items.size();
			m_items.push_back(std::move(item));
			m_filledStatus.emplace_back(true);

			return newSlotIndex;
		}


	}


	size_t addItem(T& item)
	{
		SlotIndex freeSlotIndex = getFreeSlot();

		if (freeSlotIndex != INVALID_SLOT_INDEX)
		{
			m_items[freeSlotIndex] = item;
			m_filledStatus[freeSlotIndex] = true;
			return freeSlotIndex;

		}
		else
		{
			SlotIndex newSlotIndex = m_items.size();
			m_items.push_back(item);
			m_filledStatus.emplace_back(true);
			return newSlotIndex;
		}


	}


	T& get(const SlotIndex index)
	{
		assert(m_filledStatus[index] == true && "Tried to access free slot");

		return m_items[index];
	}


	T& operator[](const size_t index)
	{
		return m_items[index];
	}

	const T& operator[](const size_t index) const
	{
		return m_items[index];
	}


	void remove(const SlotIndex slotIndex)
	{
		//m_freeSlots.push_back(slotIndex);
		m_filledStatus[slotIndex] = false;
	}


	void freeAll()
	{
		m_items.clear();
		m_items.shrink_to_fit();

		m_filledStatus.clear();
		m_filledStatus.shrink_to_fit();
	}


	const size_t size() const { return m_items.size(); }

	T* data() { return m_items.data(); }


	//I am not more than 40 percent confident of this 
	template<bool IsConst>
	class IteratorBase
	{
		using iterator_category = std::forward_iterator_tag;
		using difference_type = std::ptrdiff_t;

		using value_type = std::conditional_t<IsConst, const T, T>;
		using pointer = std::conditional_t<IsConst, const T*, T*>;
		using reference = std::conditional_t<IsConst, const T&, T&>;

		using class_type_pointer = std::conditional_t<IsConst, const SlotVector*, SlotVector*>;
	private:

		SlotVector* m_slotVector{ nullptr };
		size_t m_currentIndex{ INVALID_SLOT_INDEX };

	public:




		explicit IteratorBase(class_type_pointer slotVector, size_t index) : m_slotVector(slotVector), m_currentIndex(index) {}

		reference operator*() const { return m_slotVector->get(m_currentIndex); }
		pointer operator->() { return m_slotVector[m_currentIndex]; }

		// Prefix increment
		IteratorBase& operator++() { m_currentIndex = m_slotVector->getNextValid(m_currentIndex); return *this; }

		// Postfix increment
		IteratorBase operator++(int) { Iterator tmp = *this; m_currentIndex = m_slotVector->getNextValid(m_currentIndex); return tmp; }

		friend bool operator== (const IteratorBase& a, const IteratorBase& b) { return (a.m_currentIndex == b.m_currentIndex && a.m_slotVector == b.m_slotVector); };
		friend bool operator!= (const IteratorBase& a, const IteratorBase& b) { return (a.m_currentIndex != b.m_currentIndex || a.m_slotVector != b.m_slotVector); };

	};

	using Iterator = IteratorBase<false>;
	using ConstIterator = IteratorBase<true>;

	Iterator begin() { return Iterator(this, getFirstValidIndex()); }
	Iterator end() { return Iterator(this, getLastValidIndex()); }

	ConstIterator begin() const
	{
		return ConstIterator(this, getFirstValidIndex());
	}
	ConstIterator end()   const
	{
		return ConstIterator(this, getLastValidIndex());
	}

	ConstIterator cbegin() const
	{
		return ConstIterator(this, getFirstValidIndex());
	}

	ConstIterator cend()   const
	{
		return ConstIterator(this, getLastValidIndex());
	}

};