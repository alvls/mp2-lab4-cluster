#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <class T>
class TQueue
{
  struct Node
  {
    T value;
    Node* next;
  };

  Node* first = nullptr;
  Node* last = nullptr;
  std::size_t count = 0;
  std::size_t capacity;

public:
  explicit TQueue(std::size_t capacity) : capacity(capacity)
  {
    if (capacity == 0)
      throw std::invalid_argument("Queue capacity must be positive");
  }

  TQueue(const TQueue& other) : TQueue(other.capacity)
  {
    for (const Node* node = other.first; node != nullptr; node = node->next)
      push(node->value);
  }

  TQueue& operator=(const TQueue& other)
  {
    if (this != &other)
    {
      TQueue copy(other);
      std::swap(first, copy.first);
      std::swap(last, copy.last);
      std::swap(count, copy.count);
      std::swap(capacity, copy.capacity);
    }
    return *this;
  }

  ~TQueue()
  {
    while (!empty())
      pop();
  }

  bool empty() const
  {
    return first == nullptr;
  }

  std::size_t size() const
  {
    return count;
  }

  bool full() const
  {
    return count == capacity;
  }

  const T& front() const
  {
    if (empty())
      throw std::out_of_range("Queue is empty");
    return first->value;
  }

  bool push(const T& value)
  {
    if (full())
      return false;
    Node* node = new Node{value, nullptr};
    if (empty())
      first = node;
    else
      last->next = node;
    last = node;
    ++count;
    return true;
  }

  void pop()
  {
    if (empty())
      throw std::out_of_range("Queue is empty");
    Node* node = first;
    first = first->next;
    if (first == nullptr)
      last = nullptr;
    delete node;
    --count;
  }

  void rotate()
  {
    if (count < 2)
      return;
    last->next = first;
    last = first;
    first = first->next;
    last->next = nullptr;
  }
};

#endif
