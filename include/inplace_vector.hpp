#ifndef INPLACE_VECTOR_HPP
#define INPLACE_VECTOR_HPP

#include <cstddef>
#include <cassert>
#include <utility>
#include <stdexcept>
#include <algorithm>

template <typename T, std::size_t n_size>
struct InplaceVector {
	static constexpr std::size_t type_size {sizeof(T)};
	static constexpr std::size_t vector_size {n_size * type_size};

	using iterator = T*;
	using Iterator = iterator;
	using const_iterator = T const*;
	using ConstIterator = const_iterator;

	InplaceVector(std::initializer_list<T> const& list) {
		std::copy(list.begin(), list.end(), data());
		m_size = list.size();
	}

	InplaceVector() = default;

	T* data() noexcept {
		return reinterpret_cast<T*>(m_data);
	}

	T const* data() const noexcept {
		return reinterpret_cast<T const*>(m_data);
	}

	T& at(std::size_t index) {
		if (index >= m_size) {
			throw std::out_of_range("Index out of range");
		}
		return (*this)[index];
	}

	T const& at(std::size_t index) const {
		return const_cast<InplaceVector*>(this)->at(index);
	}

	T& operator[](std::size_t index) noexcept {
		assert(index < m_size);
		return data()[index];
	}

	T const& operator[](std::size_t index) const noexcept {
		assert(index < m_size);
		return data()[index];
	}

	void push_back(T const& value) {
		assert(m_size < n_size);
		new (data()+m_size++) T (value);
	}

	template<typename... Args>
	T& emplace_back(Args&&... args) {
		assert(m_size < n_size);
		return *(new (data()+m_size++) T (std::forward<Args>(args)...));
	}

	void pop_back() noexcept {
		assert(m_size);
		(data()+--m_size)->~T();
	}

	std::size_t size() const {
		return m_size;
	}

	Iterator begin() {
		return data();
	}

	Iterator const begin() const {
		return data();
	}

	Iterator end() {
		return data()+m_size;
	}

	Iterator const end() const {
		return data()+m_size;
	}

private:
	alignas(type_size) char m_data[vector_size];
	std::size_t m_size {};
};


#endif
