#ifndef __TQUEUE_H__
#define __TQUEUE_H__

#include <stdexcept>
#include <algorithm>

const int MIN_Q = 5;
const int MAX_Q = 50;

template<typename T>
class TQueue {
private:
    T* data;
    size_t capacity;
    int front, back, count;

public:
    TQueue(int size) {
        if (size < MIN_Q || size > MAX_Q)
            throw std::out_of_range("Queue size out of bounds");
        capacity = size;
        data = new T[capacity];
        front = 0; back = 0; count = 0;
    }

    ~TQueue() { delete[] data; }

    TQueue(const TQueue& other) {
        capacity = other.capacity;
        front = other.front; back = other.back; count = other.count;
        data = new T[capacity];
        std::copy(other.data, other.data + capacity, data);
    }

    TQueue& operator=(const TQueue& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            front = other.front; back = other.back; count = other.count;
            data = new T[capacity];
            std::copy(other.data, other.data + capacity, data);
        }
        return *this;
    }

    void Push(const T& value) {
        if (count == (int)capacity) throw std::length_error("Queue overflow");
        data[back] = value;
        back = (back + 1) % capacity;
        count++;
    }

    T Pop() {
        if (count == 0) throw std::out_of_range("Queue underflow");
        T value = data[front];
        front = (front + 1) % capacity;
        count--;
        return value;
    }

    T Peek() const {
        if (count == 0) throw std::out_of_range("Queue is empty");
        return data[front];
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == (int)capacity; }
};

#endif