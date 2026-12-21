#pragma once
#include <utility>
#include <iostream>
#include <stdexcept>

template <typename T>
struct Node {
	T data;
	Node* next;
	Node(const T& val, Node* nxt = nullptr) : data(val), next(nxt) {}
};

template <typename T>
class TList {
	Node<T>* head;
	Node<T>* tail;
	size_t sz;
public:
	TList() : head(nullptr), tail(nullptr), sz(0) {}

	TList(const TList& l) : head(nullptr), tail(nullptr), sz(0) {
		for (Node<T>* p = l.head; p != nullptr; p = p->next) pushBack(p->data);
	}

	TList& operator=(const TList& l) {
		if (this == &l) return *this;
		TList tmp(l);
		swap(*this, tmp);
		return *this;
	}

	~TList() {
		clear();
	}

	TList(TList&& l) noexcept : head(nullptr), tail(nullptr), sz(0) {
		swap(*this, l);
	}

	TList& operator=(TList&& l) noexcept {
		if (this != &l) {
			clear();
			swap(*this, l);
		}
		return *this;
	}


	bool isEmpty() const { return head == nullptr; }
	Node<T>* getHead() const { return head; }
	size_t getSize() const { return sz; }

	void pushFront(const T& val) {
		head = new Node<T>(val, head);
		if (tail == nullptr) tail = head;
		sz += 1;
	}

	void pushBack(const T& val) {
		Node<T>* temp = new Node<T>(val);
		if (isEmpty()) head = tail = temp;
		else {
			tail->next = temp;
			tail = temp;
		}
		sz += 1;
	}

	void popFront() {
		if (isEmpty()) throw std::invalid_argument("list is empty");
		Node<T>* temp = head;
		head = head->next;
		delete temp;
		sz -= 1;
		if (head == nullptr) tail = nullptr;
	}

	T& top() {
		if (isEmpty()) throw std::invalid_argument("list is empty");
		return head->data;
	}

	const T& top() const {
		if (isEmpty()) throw std::invalid_argument("list is empty");
		return head->data;
	}

	void clear() {
		while (!isEmpty()) popFront();
	}

	bool operator==(const TList& l) const noexcept {
		if (sz != l.sz) return false;
		Node<T>* tmp1 = head;
		Node<T>* tmp2 = l.head;
		while (tmp1 != nullptr) {
			if (tmp1->data != tmp2->data) return false;
			tmp1 = tmp1->next;
			tmp2 = tmp2->next;
		}
		return true;
	}

	bool operator!=(const TList& other) const noexcept {
		return !(*this == other);
	} 

	friend void swap(TList& lhs, TList& rhs) noexcept {
		std::swap(lhs.head, rhs.head);
		std::swap(lhs.tail, rhs.tail);
		std::swap(lhs.sz, rhs.sz);
	}
};

//Задача 15: Проверить список на наличие цикла
template <typename T>
bool hasCycle(Node<T>* head) {
	Node<T>* slow = head;
	Node<T>* fast = head;

	while (fast != nullptr && fast->next != nullptr) {
		slow = slow->next;
		fast = fast->next->next;
		if (slow == fast) return true;
	}
	return false;
}