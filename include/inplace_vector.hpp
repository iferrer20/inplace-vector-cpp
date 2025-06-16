#ifndef INPLACE_VECTOR_HPP
#define INPLACE_VECTOR_HPP

#include <cstddef>
#include <cassert>
#include <utility>
#include <stdexcept>
#include <algorithm>
#include <memory>

template <typename e_type, std::size_t v_size>
struct InplaceVector {

	static constexpr std::size_t type_size = sizeof(e_type);
	static constexpr std::size_t vector_size = v_size;
	static constexpr std::size_t vector_size_b = v_size * type_size;

	using type = e_type;
	using iterator = type*;
	using Iterator = iterator;
	using IteratorConst = type const*;
	using const_iterator = type const*;

	InplaceVector(std::initializer_list<type> const& list) {
		std::uninitialized_copy(list.begin(), list.end(), data());
		m_size = list.size();
	}

	InplaceVector() = default;

	InplaceVector(InplaceVector const& other) {
		std::uninitialized_copy(other.begin(), other.end(), data());
		m_size = other.size();
	}

	~InplaceVector() {
		clear();
	}

	InplaceVector& operator=(InplaceVector const& other) {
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

	void erase(Iterator pos) noexcept {
		erase(pos, pos+1);
	}

	void erase(IteratorConst pos) noexcept {
		erase(pos, pos+1);
	}

	void erase(IteratorConst first, IteratorConst last) noexcept {
		erase(const_cast<Iterator>(first), const_cast<Iterator>(last));
	}

	void erase(Iterator first, Iterator last) noexcept {
		assert(first >= begin() && first < end());
		assert(last >= begin() && last <= end());

		auto distance = last-first;
		for (Iterator it = first; it != (end()-distance); ++it) {
			*it = std::move(*(it+distance));
		}

		for (Iterator it = end()-distance; it != end(); ++it) {
			it->~type();
		}

		m_size -= distance;
	}

	void push_back(type const& value) {
		assert(m_size < vector_size);
		new (data()+m_size++) type (value);
	}

	template<typename... Args>
	type& emplace_back(Args&&... args) {
		assert(m_size < vector_size);
		return *(new (data()+m_size++) type (std::forward<Args>(args)...));
	}

	void pop_back() noexcept {
		assert(m_size);
		(data()+--m_size)->~type();
	}

	void clear() noexcept {
		for (auto it = begin(); it != end(); ++it) {
			it->~type();
		}
		m_size = 0;
	}

	std::size_t size() const {
		return m_size;
	}

	Iterator begin() {
		return data();
	}

	IteratorConst begin() const {
		return data();
	}

	IteratorConst cbegin() const {
		return begin();
	}

	Iterator end() {
		return data()+m_size;
	}

	IteratorConst end() const {
		return data()+m_size;
	}

	IteratorConst cend() const {
		return end();
	}

private:
	alignas(type_size) char m_data[vector_size_b];
	std::size_t m_size {};
};


#endif
