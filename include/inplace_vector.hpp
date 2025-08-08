#ifndef INPLACE_VECTOR_HPP
#define INPLACE_VECTOR_HPP

#include <cstddef>
#include <cassert>
#include <utility>
#include <stdexcept>
#include <algorithm>
#include <type_traits>
#include <memory>

template <typename e_type, std::size_t v_size>
struct InplaceVector {

	using type = e_type;
	using iterator = type*;
	using Iterator = iterator;
	using IteratorConst = type const*;
	using const_iterator = type const*;

	static constexpr std::size_t type_size = sizeof(type);
	static constexpr std::size_t vector_size = v_size;
	static constexpr std::size_t vector_size_b = v_size * type_size;
	static constexpr bool is_nothrow_copy_constructible = std::is_nothrow_copy_constructible_v<type>;
	static constexpr bool is_nothrow_copy_assignable = std::is_nothrow_copy_assignable_v<type>;
	static constexpr bool is_nothrow_move_constructible = std::is_nothrow_move_constructible_v<type>;
	static constexpr bool is_nothrow_move_assignable = std::is_nothrow_move_assignable_v<type>;
	static constexpr bool is_nothrow_constructible = std::is_nothrow_constructible_v<type>;

	InplaceVector(std::size_t size, type const& value) noexcept(is_nothrow_copy_constructible) {
		assert(size <= v_size);
		std::uninitialized_fill(data(), data()+size, value);
		m_size = size;
	}

	InplaceVector(std::initializer_list<type> const& list) noexcept(is_nothrow_copy_constructible) {
		assert(list.size() <= v_size);
		// Note: std::uninitialized_copy will destroy the copies if throws and won't assign m_size
		std::uninitialized_copy(list.begin(), list.end(), data());
		m_size = list.size();
	}

	InplaceVector() = default;

	InplaceVector(InplaceVector const& other) noexcept(is_nothrow_copy_constructible) {
		std::uninitialized_copy(other.begin(), other.end(), data());
		m_size = other.size();
	}

	~InplaceVector() {
		clear();
	}

	InplaceVector& operator=(InplaceVector const& other) noexcept(is_nothrow_copy_constructible && is_nothrow_copy_assignable) {
		std::copy(other.begin(), other.begin()+std::min(size(), other.size()), data());
		if (other.size() > size()) std::uninitialized_copy(other.begin()+size(), other.begin()+other.size(), data());
		else if (other.size() < size()) erase(begin()+other.size(), end());
		m_size = other.size();
		return *this;
	}

	type* data() noexcept {
		return reinterpret_cast<type*>(m_data);
	}

	type const* data() const noexcept {
		return reinterpret_cast<type const*>(m_data);
	}

	type& at(std::size_t index) {
		if (index >= m_size) {
			throw std::out_of_range("Index out of range");
		}
		return (*this)[index];
	}

	type const& at(std::size_t index) const {
		return const_cast<InplaceVector*>(this)->at(index);
	}

	type& operator[](std::size_t index) noexcept {
		assert(index < m_size);
		return data()[index];
	}

	type const& operator[](std::size_t index) const noexcept {
		assert(index < m_size);
		return data()[index];
	}

	Iterator erase(Iterator pos) {
		return erase(pos, pos+1);
	}

	Iterator erase(IteratorConst pos) {
		return erase(pos, pos+1);
	}

	Iterator erase(IteratorConst first, IteratorConst last) {
		return erase(const_cast<Iterator>(first), const_cast<Iterator>(last));
	}

	Iterator erase(Iterator first, Iterator last) noexcept(is_nothrow_move_assignable) {
		assert(first >= begin() && first < end());
		assert(last >= begin() && last <= end());

		auto distance = last-first;
		if (distance == 0) return end(); // Avoid unneeded moves
		std::move(first+distance, end(), first);
		std::destroy(end()-distance, end());

		m_size -= distance;

		return end();
	}

	void push_back(type const& value) noexcept(is_nothrow_copy_constructible) {
		assert(m_size < vector_size);
		new (data()+m_size) type (value);
		m_size++;
	}

	void push_back(type&& value) noexcept(is_nothrow_move_constructible) {
		assert(m_size < vector_size);
		new (data()+m_size) type (std::move(value));
		m_size++;
	}

	template <typename... Args>
	type& emplace_back(Args&&... args) noexcept(std::is_nothrow_constructible_v<type, Args&&...>) {
		assert(m_size < vector_size);
		type& ref = *(new (data()+m_size) type (std::forward<Args>(args)...));
		m_size++;
		return ref;
	}

	void pop_back() noexcept {
		assert(m_size);
		(data()+--m_size)->~type();
	}

	void clear() noexcept {
		std::destroy(begin(), end());
		m_size = 0;
	}

	std::size_t size() const noexcept {
		return m_size;
	}

	Iterator begin() noexcept {
		return data();
	}

	IteratorConst begin() const noexcept {
		return data();
	}

	IteratorConst cbegin() const noexcept {
		return begin();
	}

	Iterator end() noexcept {
		return data()+m_size;
	}

	IteratorConst end() const noexcept {
		return data()+m_size;
	}

	IteratorConst cend() const noexcept {
		return end();
	}

private:
	std::size_t m_size {};
	alignas(alignof(type)) char m_data[vector_size_b];
};


#endif
