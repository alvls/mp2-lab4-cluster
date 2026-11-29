#pragma once

#include <stdexcept>

using namespace std;

template <typename T>
class TQueue
{
private:
    T* pMem;         
    int maxSize;   
    int head;         
    int tail;        
    int count;       

public:
    explicit TQueue(int _maxSize = 10)
    {
        if (_maxSize <= 0)
            throw invalid_argument("Размер очереди должен быть положительным");

        maxSize = _maxSize;
        pMem = new T[maxSize];
        head = 0;
        tail = 0;
        count = 0;
    }

    TQueue(const TQueue<T>& other)
    {
        maxSize = other.maxSize;
        head = other.head;
        tail = other.tail;
        count = other.count;
        pMem = new T[maxSize];
        for (int i = 0; i < maxSize; i++)
            pMem[i] = other.pMem[i];
    }

    ~TQueue()
    {
        delete[] pMem;
    }

    TQueue<T>& operator=(const TQueue<T>& other)
    {
        if (this == &other)
            return *this;

        delete[] pMem;
        maxSize = other.maxSize;
        head = other.head;
        tail = other.tail;
        count = other.count;
        pMem = new T[maxSize];
        for (int i = 0; i < maxSize; i++)
            pMem[i] = other.pMem[i];

        return *this;
    }

    bool IsEmpty() const { return count == 0; }
    bool IsFull() const { return count == maxSize; }
    int GetSize() const { return count; }
    int GetMaxSize() const { return maxSize; }

  
    void Push(const T& val)
    {
        if (IsFull())
            throw overflow_error("Очередь переполнена");

        pMem[tail] = val;
        tail = (tail + 1) % maxSize; 
        count++;
    }

   
    T Pop()
    {
        if (IsEmpty())
            throw underflow_error("Очередь пуста");

        T val = pMem[head];
        head = (head + 1) % maxSize; 
        count--;
        return val;
    }


    const T& Top() const
    {
        if (IsEmpty())
            throw underflow_error("Очередь пуста");

        return pMem[head];
    }
};