#include "event_queue.h"
#include <stdexcept>
#include <utility>

namespace cluster {

    bool EventQueue::empty() const {
        return heap_.empty();
    }

    std::size_t EventQueue::size() const {
        return heap_.size();
    }

    void EventQueue::push(const Event& e) {
        heap_.push_back(e);
        siftUp(heap_.size() - 1);
    }

    const Event& EventQueue::top() const {
        if (heap_.empty()) {
            throw std::underflow_error("EventQueue::top on empty queue");
        }
        return heap_.front();
    }

    void EventQueue::pop() {
        if (heap_.empty()) {
            throw std::underflow_error("EventQueue::pop on empty queue");
        }
        heap_.front() = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) {
            siftDown(0);
        }
    }

    void EventQueue::siftUp(std::size_t index) {
        while (index > 0) {
            std::size_t parent = (index - 1) / 2;
            if (!comesBefore(heap_[index], heap_[parent])) break;
            std::swap(heap_[index], heap_[parent]);
            index = parent;
        }
    }

    void EventQueue::siftDown(std::size_t index) {
        std::size_t n = heap_.size();
        while (true) {
            std::size_t left = 2 * index + 1;
            std::size_t right = 2 * index + 2;
            std::size_t smallest = index;

            if (left < n && comesBefore(heap_[left], heap_[smallest])) {
                smallest = left;
            }
            if (right < n && comesBefore(heap_[right], heap_[smallest])) {
                smallest = right;
            }
            if (smallest == index) break;

            std::swap(heap_[index], heap_[smallest]);
            index = smallest;
        }
    }

} // namespace cluster