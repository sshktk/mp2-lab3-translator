#pragma once
#include <utility>
#include <iostream>
#include <stdexcept>

const int MaxMemSize = 25;
const int MAX_STACK_SIZE = 10000000;

template <typename T>
class TStack {
protected:
	T* pMem;
	int MemSize;
	int DataCount;
	int Hi;
	virtual int GetNextIndex(int index) {
		return ++index;
	};
public:
	TStack(int sz = MaxMemSize) {
		if (sz <= 0 || sz > MAX_STACK_SIZE) throw std::out_of_range("invalid stack size");
		DataCount = 0;
		MemSize = sz;
		pMem = new T[MemSize];
		Hi = -1;
	}
	
	TStack(const TStack& s) {
		MemSize = s.MemSize;
		DataCount = s.DataCount;
		Hi = s.Hi;
		pMem = new T[MemSize];
		for (size_t i = 0; i < DataCount; ++i) pMem[i] = s.pMem[i];
	}

	TStack& operator=(const TStack& s) {
		if (this == &s) return *this;
		TStack tmp(s);
		swap(*this, tmp);
		return *this;
	}

	virtual ~TStack() {
		delete[] pMem;
		pMem = nullptr;
		DataCount = 0;
		Hi = -1;
	}

	TStack(TStack&& s) noexcept : pMem(nullptr), MemSize(0), DataCount(0), Hi(-1) {
		swap(*this, s);
	}
	
	TStack& operator=(TStack&& s) noexcept {
		if (this == &s) return *this;
		delete[] pMem;
		pMem = nullptr;
		DataCount = 0;
		Hi = -1;
		swap(*this, s);
		return *this;
	}

	bool isEmpty() const { return DataCount == 0; }
	bool isFull() const { return DataCount == MemSize; }
	int getSize() const { return DataCount; }
	int getMemSize() const { return MemSize; }

	void Put(const T& val) {
		if (isFull()) throw std::invalid_argument("stack is full");
		pMem[++Hi] = val;
		++DataCount;
	}

	virtual T Get() {
		if (isEmpty()) throw std::invalid_argument("stack is empty");
		--DataCount;
		return pMem[Hi--];
	}

	T& top() {
		if (isEmpty()) throw std::invalid_argument("stack is empty");
		return pMem[Hi];
	}

	const T& top() const {
		if (isEmpty()) throw std::invalid_argument("stack is empty");
		return pMem[Hi];
	}

	void clear() {
		DataCount = 0;
		Hi = -1;
	}

	bool operator==(const TStack& s) const noexcept {
		if (DataCount != s.DataCount) return false;
		for (size_t i = 0; i < DataCount; ++i)
			if (pMem[i] != s.pMem[i]) 
				return false;
		return true;
	}

	bool operator!=(const TStack& s) const noexcept {
		return !(*this == s);
	}

	friend void swap(TStack& lhs, TStack& rhs) noexcept
	{
		std::swap(lhs.pMem, rhs.pMem);
		std::swap(lhs.MemSize, rhs.MemSize);
		std::swap(lhs.DataCount, rhs.DataCount);
		std::swap(lhs.Hi, rhs.Hi);
	}
};