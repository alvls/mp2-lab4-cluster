#pragma once
#pragma once

#include "entities.h"
#include <vector>
#include <cstddef>

namespace cluster {

    enum class EventType {
        TaskArrival,
        TaskFinished,
        NodeFailed
    };

    struct Event {
        double time;
        EventType type;
        TaskId taskId = -1;
        NodeId nodeId = -1;
        std::size_t sequence = 0;
    };

    class EventQueue {
    public:
        bool empty() const;
        std::size_t size() const;

        void push(const Event& e);
        const Event& top() const;
        void pop();

    private:
        std::vector<Event> heap_;

        static bool comesBefore(const Event& a, const Event& b) {
            if (a.time != b.time) return a.time < b.time;
            return a.sequence < b.sequence;
        }

        void siftUp(std::size_t index);
        void siftDown(std::size_t index);
    };

}