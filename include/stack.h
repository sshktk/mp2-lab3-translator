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
	
	virtual void repack() {
		if (MemSize >= MAX_STACK_SIZE) throw std::out_of_range("max size stack");
		int size = 0;
		if (MemSize > MAX_STACK_SIZE / 2) size = MAX_STACK_SIZE;
		else size = MemSize * 2;

		T* Mem = new T[size];
		for (size_t i = 0; i < DataCount; ++i) Mem[i] = pMem[i];
		delete[] pMem;
		pMem = Mem;
		MemSize = size;
	}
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
		if (isFull()) repack();
		Hi = GetNextIndex(Hi);
		pMem[Hi] = val;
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

template <typename T>
class TQueue : public TStack<T> {
protected:
	int Li;
	int GetNextIndex(int index) override {
		return (index + 1) % this->MemSize;
	}
	void repack() override {
		if (this->MemSize >= MAX_STACK_SIZE) throw std::out_of_range("max queue stack");
		int size = 0;
		if (this->MemSize > MAX_STACK_SIZE / 2) size = MAX_STACK_SIZE;
		else size = this->MemSize * 2;

		T* Mem = new T[size];
		int tmp = Li;
		for (size_t i = 0; i < this->DataCount; ++i) {
			Mem[i] = this->pMem[tmp];
			tmp = (tmp + 1) % this->MemSize;

		}
		delete[] this->pMem;
		this->pMem = Mem;
		this->MemSize = size;
		Li = 0;
		this->Hi = this->DataCount - 1;
	}
public:
	TQueue(int sz = MaxMemSize) : TStack<T>(sz), Li(0) {}

	TQueue(const TQueue& q) : TStack<T>(q), Li(q.Li) {
		for (int i = this->DataCount; i < this->MemSize; ++i) this->pMem[i] = q.pMem[i];
	}

	TQueue& operator=(const TQueue& q) {
		if (this == &q) return *this;
		TQueue tmp(q);
		swap(*this, tmp);
		return *this;
	}

	TQueue(TQueue&& q) noexcept : TStack<T>(std::move(q)), Li(q.Li) {
		q.Li = 0;
	}

	TQueue& operator=(TQueue&& q) noexcept {
		if (this == &q) return *this;
		TStack<T>::operator=(std::move(q));
		Li = q.Li;
		q.Li = 0;
		return *this;
	}

	T Get() override {
		if (this->isEmpty()) throw std::invalid_argument("queue is empty");
		T val = this->pMem[Li];
		Li = GetNextIndex(Li);
		--this->DataCount;
		return val;
	}

	T& top() {
		if (this->isEmpty()) throw std::invalid_argument("queue is empty");
		return this->pMem[Li];
	}

	const T& top() const {
		if (this->isEmpty()) throw std::invalid_argument("queue is empty");
		return this->pMem[Li];
	}

	void clear() {
		TStack<T>::clear();
		Li = 0;
	}

	bool operator==(const TQueue& q) const noexcept {
		if (this->DataCount != q.DataCount) return false;
		int ind1 = Li;
		int ind2 = q.Li;
		for (size_t i = 0; i < this->DataCount; ++i) {
			if (this->pMem[ind1] != q.pMem[ind2]) return false;
			ind1 = (ind1 + 1) % this->MemSize;
			ind2 = (ind2 + 1) % q.MemSize;
		}
		return true;
	}

	bool operator!=(const TQueue& q) const noexcept {
		return !(*this == q);
	}

	friend void swap(TQueue& lhs, TQueue& rhs) noexcept 
	{
		swap(static_cast<TStack<T>&>(lhs), static_cast<TStack<T>&>(rhs));
		std::swap(lhs.Li, rhs.Li);
	}
};

//Задача: Стек с поддержкой минимума
template <typename T>
class MinStack : public TStack<T> {
	TStack<T> min;
public:
	MinStack(int sz = MaxMemSize) : TStack<T>(sz), min(sz) {}

	void Put(const T& val) {
		TStack<T>::Put(val);
		if (min.isEmpty() || val <= min.top()) min.Put(val);
	}

	T Get() override {
		T val = TStack<T>::Get();
		if (val == min.top()) min.Get();
		return val;
	}

	const T& getMin() const {
		return min.top();
	}

	void clear() {
		TStack<T>::clear();
		min.clear();
	}
};