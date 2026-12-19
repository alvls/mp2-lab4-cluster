#ifndef __TQUEUE_H__
#define __TQUEUE_H__

#include <stdexcept>
#include <algorithm>

const int MIN_Q = 5;
const int MAX_Q = 50;

template<typename T>
class TQueue {
protected:
    size_t sz;
    T* pMem;
    int head, tail, count;
public:
    TQueue(int size) {
        if (size < MIN_Q || size > MAX_Q)
            throw std::out_of_range("Queue size must be between 5 and 50");
        sz = size; head = 0; tail = 0; count = 0;
        pMem = new T[sz];
    }
    ~TQueue() { delete[] pMem; }

    TQueue(const TQueue& other) {
        sz = other.sz; head = other.head; tail = other.tail; count = other.count;
        pMem = new T[other.sz];
        std::copy(other.pMem, other.pMem + sz, pMem);
    }

    void Push(const T& val) {
        if (count == (int)sz) throw std::length_error("Queue is full");
        pMem[tail] = val;
        tail = (tail + 1) % sz;
        count++;
    }
    T Pop() {
        if (count == 0) throw std::out_of_range("Queue is empty");
        T val = pMem[head];
        head = (head + 1) % sz;
        count--;
        return val;
    }
    T Peek() const {
        if (count == 0) throw std::out_of_range("Queue is empty");
        return pMem[head];
    }
    bool is_empty() const { return count == 0; }
    bool is_full() const { return count == (int)sz; }

    friend void swap(TQueue& lhs, TQueue& rhs) noexcept {
        std::swap(lhs.pMem, rhs.pMem);
        std::swap(lhs.sz, rhs.sz);
        std::swap(lhs.head, rhs.head);
        std::swap(lhs.tail, rhs.tail);
        std::swap(lhs.count, rhs.count);
    }
    TQueue& operator=(const TQueue& a) {
        if (this != &a) { TQueue temp(a); swap(*this, temp); }
        return *this;
    }
};
#endif
