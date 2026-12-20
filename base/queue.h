#ifndef TQUEUE_H
#define TQUEUE_H

#include <stdexcept>

const int MaxQueueSize = 50;

template <class T>
class TQueue
{
  T data[MaxQueueSize] = {};
  int capacity;
  int head = 0;
  int count = 0;

public:
  explicit TQueue(int size = MaxQueueSize) : capacity(size)
  {
    if (size < 1 || size > MaxQueueSize)
      throw std::out_of_range("TQueue: invalid size");
  }

  void Push(const T& value)
  {
    if (IsFull())
      throw std::overflow_error("TQueue: queue is full");

    int tail = (head + count) % capacity;
    data[tail] = value;
    ++count;
  }

  T Front() const
  {
    if (IsEmpty())
      throw std::underflow_error("TQueue: queue is empty");
    return data[head];
  }

  T Pop()
  {
    T value = Front();
    head = (head + 1) % capacity;
    --count;
    return value;
  }

  bool IsEmpty() const { return count == 0; }
  bool IsFull() const { return count == capacity; }
  int Size() const { return count; }

  void Clear()
  {
    head = 0;
    count = 0;
  }
};

#endif
