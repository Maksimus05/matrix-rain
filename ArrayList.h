#pragma once
#include "MyList.h"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class ArrayList : public MyList<T> {
	T* data_{ nullptr };
	std::size_t size_{ 0 };
	std::size_t cap_{ 0 };

public:
	ArrayList() = default;
	explicit ArrayList(std::size_t reserveSize) { reserve(reserveSize); }
	~ArrayList() { delete[] data_; }

	ArrayList(const ArrayList& other) { reserve(other.size_); for (std::size_t i = 0; i < other.size_; ++i) push_back(other.data_[i]); }
	ArrayList& operator=(const ArrayList& other) {
		if (this != &other) { clear(); reserve(other.size_); for (std::size_t i = 0; i < other.size_; ++i) push_back(other.data_[i]); }
		return *this;
	}
	ArrayList(ArrayList&& other) noexcept { moveFrom(std::move(other)); }
	ArrayList& operator=(ArrayList&& other) noexcept {
		if (this != &other) { delete[] data_; moveFrom(std::move(other)); }
		return *this;
	}

	T* begin() { return data_; }
	T* end() { return data_ + size_; }
	const T* begin() const { return data_; }
	const T* end()   const { return data_ + size_; }

	void push_back(const T& value) override { ensure(); data_[size_++] = value; }
	void push_back(T&& value) override { ensure(); data_[size_++] = std::move(value); }

	void insert(std::size_t index, const T& value) override {
		if (index > size_) throw std::out_of_range("insert index");
		ensure();
		for (std::size_t i = size_; i > index; --i) data_[i] = std::move(data_[i - 1]);
		data_[index] = value;
		++size_;
	}
	void insert(std::size_t index, T&& value) override {
		if (index > size_) throw std::out_of_range("insert index");
		ensure();
		for (std::size_t i = size_; i > index; --i) data_[i] = std::move(data_[i - 1]);
		data_[index] = std::move(value);
		++size_;
	}

	void erase(std::size_t index) override {
		if (index >= size_) throw std::out_of_range("erase index");
		for (std::size_t i = index; i + 1 < size_; ++i) data_[i] = std::move(data_[i + 1]);
		--size_;
	}

	std::size_t size() const override { return size_; }
	void clear() override { size_ = 0; }

	T& operator[](std::size_t i) { return data_[i]; }
	const T& operator[](std::size_t i) const { return data_[i]; }
	T& at(std::size_t i) { if (i >= size_) throw std::out_of_range("at"); return data_[i]; }
	const T& at(std::size_t i) const { if (i >= size_) throw std::out_of_range("at"); return data_[i]; }

	std::size_t capacity() const { return cap_; }
	void reserve(std::size_t newCap) {
		if (newCap <= cap_) return;
		T* nd = new T[newCap];

		for (std::size_t i = 0; i < size_; ++i) {
			nd[i] = std::move(data_[i]);
		}

		delete[] data_;
		data_ = nd;
		cap_ = newCap;
	}

private:
	void ensure() { if (size_ == cap_) reserve(cap_ ? cap_ * 2 : 8); }
	void moveFrom(ArrayList&& o) {
		data_ = o.data_; size_ = o.size_; cap_ = o.cap_;
		o.data_ = nullptr; o.size_ = o.cap_ = 0;
	}
};
