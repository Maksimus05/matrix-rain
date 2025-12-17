#pragma once
#include "MyList.h"
#include <cstddef>
#include <utility>
#include <stdexcept>

template <typename T>
class LinkedList : public MyList<T> {
	struct Node {
		T value;
		Node* prev{ nullptr };
		Node* next{ nullptr };
		template<typename U>
		explicit Node(U&& v) : value(std::forward<U>(v)) {}
	};

	Node* head{ nullptr };
	Node* tail{ nullptr };
	std::size_t count{ 0 };

public:
	LinkedList() = default;
	~LinkedList() { clear(); }

	LinkedList(const LinkedList&) = delete;
	LinkedList& operator=(const LinkedList&) = delete;

	LinkedList(LinkedList&& other) noexcept { moveFrom(std::move(other)); }
	LinkedList& operator=(LinkedList&& other) noexcept {
		if (this != &other) { clear(); moveFrom(std::move(other)); }
		return *this;
	}

	class iterator {
		Node* p{ nullptr };
	public:
		iterator() = default;
		explicit iterator(Node* n) : p(n) {}
		T& operator*() const { return p->value; }
		T* operator->() const { return &p->value; }
		iterator& operator++() { p = p ? p->next : nullptr; return *this; }
		iterator operator++(int) { iterator tmp(*this); ++(*this); return tmp; }
		bool operator==(const iterator& rhs) const { return p == rhs.p; }
		bool operator!=(const iterator& rhs) const { return p != rhs.p; }
		Node* node() const { return p; }
	};

	class const_iterator {
		const Node* p{ nullptr };
	public:
		const_iterator() = default;
		explicit const_iterator(const Node* n) : p(n) {}
		const T& operator*() const { return p->value; }
		const T* operator->() const { return &p->value; }
		const_iterator& operator++() { p = p ? p->next : nullptr; return *this; }
		const_iterator operator++(int) { const_iterator tmp(*this); ++(*this); return tmp; }
		bool operator==(const const_iterator& rhs) const { return p == rhs.p; }
		bool operator!=(const const_iterator& rhs) const { return p != rhs.p; }
	};

	iterator begin() { return iterator(head); }
	iterator end() { return iterator(nullptr); }
	const_iterator begin() const { return const_iterator(head); }
	const_iterator end()   const { return const_iterator(nullptr); }


	void push_back(const T& value) override {
		T& v = const_cast<T&>(value);
		emplace_back(std::move(v));
	}
	void insert(std::size_t index, const T& value) override {
		T& v = const_cast<T&>(value);
		emplace_at(index, std::move(v));
	}


	void push_back(T&& value) override { emplace_back(std::move(value)); }

	void insert(std::size_t index, T&& value) override { emplace_at(index, std::move(value)); }


	void erase(std::size_t index) override {
		Node* n = nodeAt(index);
		unlinkAndDelete(n);
	}

	std::size_t size() const override { return count; }

	void clear() override {
		Node* n = head;
		while (n) {
			Node* next = n->next;
			delete n;
			n = next;
		}
		head = tail = nullptr;
		count = 0;
	}

	iterator erase(iterator it) {
		Node* n = it.node();
		if (!n) return it;
		Node* next = n->next;
		unlinkAndDelete(n);
		return iterator(next);
	}

private:
	template<typename U>
	void emplace_back(U&& v) {
		Node* n = new Node(std::forward<U>(v));
		if (!tail) head = tail = n;
		else { tail->next = n; n->prev = tail; tail = n; }
		++count;
	}

	template<typename U>
	void emplace_at(std::size_t index, U&& v) {
		if (index > count) throw std::out_of_range("insert index");
		if (index == count) { emplace_back(std::forward<U>(v)); return; }
		Node* pos = nodeAt(index);
		Node* n = new Node(std::forward<U>(v));
		n->next = pos; n->prev = pos->prev;
		if (pos->prev) pos->prev->next = n; else head = n;
		pos->prev = n;
		++count;
	}

	Node* nodeAt(std::size_t index) const {
		if (index >= count) throw std::out_of_range("index");
		Node* n;
		if (index < count / 2) { n = head; for (std::size_t i = 0; i < index; ++i) n = n->next; }
		else { n = tail; for (std::size_t i = count - 1; i > index; --i) n = n->prev; }
		return n;
	}

	void unlinkAndDelete(Node* n) {
		if (!n) return;
		if (n->prev) n->prev->next = n->next; else head = n->next;
		if (n->next) n->next->prev = n->prev; else tail = n->prev;
		delete n;
		--count;
	}
	void moveFrom(LinkedList&& other) {
		head = other.head; tail = other.tail; count = other.count;
		other.head = other.tail = nullptr; other.count = 0;
	}
};
