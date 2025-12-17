#pragma once

#include <cstddef>

template <typename T>
class MyList {
public:
	virtual ~MyList() = default;

	virtual void push_back(const T& value) = 0;
	virtual void push_back(T&& value) = 0;

	virtual void insert(std::size_t index, const T& value) = 0;
	virtual void insert(std::size_t index, T&& value) = 0;

	virtual void erase(std::size_t index) = 0;

	virtual std::size_t size() const = 0;

	virtual void clear() = 0;
	virtual bool empty() const { return size() == 0; }
};
