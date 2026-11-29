#pragma once
#include <stdexcept>

template <class T>
class TQueue {
private:
    T* pMem;
    int maxSize;
    int head;
    int tail;
    int count;

public:
    explicit TQueue(int _maxSize = 10) {
        if (_maxSize <= 0) {
            throw std::invalid_argument("Queue size must be positive");
        }
        maxSize = _maxSize;
        pMem = new T[maxSize];
        head = 0;
        tail = -1;
        count = 0;
    }

    TQueue(const TQueue& q) {
        maxSize = q.maxSize;
        head = q.head;
        tail = q.tail;
        count = q.count;
        pMem = new T[maxSize];
        for (int i = 0; i < maxSize; ++i) {
            pMem[i] = q.pMem[i];
        }
    }

    TQueue& operator=(const TQueue& q) {
        if (this == &q) return *this;
        delete[] pMem;
        maxSize = q.maxSize;
        head = q.head;
        tail = q.tail;
        count = q.count;
        pMem = new T[maxSize];
        for (int i = 0; i < maxSize; ++i) {
            pMem[i] = q.pMem[i];
        }
        return *this;
    }

    ~TQueue() {
        delete[] pMem;
    }

    bool IsEmpty() const { return count == 0; }
    bool IsFull() const { return count == maxSize; }
    int GetCount() const { return count; }
    int GetMaxSize() const { return maxSize; }

    void Push(const T& elem) {
        if (IsFull()) {
            throw std::overflow_error("Queue is full");
        }
        tail = (tail + 1) % maxSize;
        pMem[tail] = elem;
        count++;
    }

    T Pop() {
        if (IsEmpty()) {
            throw std::underflow_error("Queue is empty");
        }
        T elem = pMem[head];
        head = (head + 1) % maxSize;
        count--;
        return elem;
    }

    T Front() const {
        if (IsEmpty()) {
            throw std::underflow_error("Queue is empty");
        }
        return pMem[head];
    }
};
