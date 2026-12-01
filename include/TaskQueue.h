#pragma once
#include <stdexcept>
#include <algorithm>


template <typename T>
class TaskQueue {
private:
    T* memory;       
    int maxCapacity; 
    int count;      
    int start;       
    int end;         

public:
    TaskQueue(int size) {
        if (size < 1 || size > 50) 
            throw std::invalid_argument("Неверный размер очереди");
        maxCapacity = size;
        memory = new T[maxCapacity];
        count = 0;
        start = 0;
        end = 0;
    }

    ~TaskQueue() { delete[] memory; }

    
    TaskQueue(const TaskQueue& other) {
        maxCapacity = other.maxCapacity;
        count = other.count;
        start = other.start;
        end = other.end;
        memory = new T[maxCapacity];
        std::copy(other.memory, other.memory + maxCapacity, memory);
    }

    TaskQueue& operator=(const TaskQueue& other) {
        if (this != &other) {
            delete[] memory;
            maxCapacity = other.maxCapacity;
            count = other.count;
            start = other.start;
            end = other.end;
            memory = new T[maxCapacity];
            std::copy(other.memory, other.memory + maxCapacity, memory);
        }
        return *this;
    }

    void push(const T& val) {
        if (isFull()) 
            throw std::overflow_error("Очередь переполнена");
        memory[end] = val;
        end = (end + 1) % maxCapacity; 
        count++;
    }

    T pop() {
        if (isEmpty()) 
            throw std::underflow_error("Очередь пуста");
        T val = memory[start];
        start = (start + 1) % maxCapacity; 
        count--;
        return val;
    }

    T peek() const {
        if (isEmpty()) 
            throw std::underflow_error("Очередь пуста");
        return memory[start];
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == maxCapacity; }
    int getSize() const { return count; }
};