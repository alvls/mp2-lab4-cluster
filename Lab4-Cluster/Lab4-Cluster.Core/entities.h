#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace cluster {

    // Идентификаторы сущностей. Значения по умолчанию -1 = "не задан"
    using NodeId = std::int32_t;
    using TaskId = std::int64_t;


    enum class TaskState {
        Pending,
        Running,
        Finished,
        Failed
    };

    inline bool isTerminal(TaskState s) {
        return s == TaskState::Finished || s == TaskState::Failed;
    }

    struct Node {
        NodeId id = -1;
        int cpuTotal = 0;
        int cpuUsed = 0;
        int ramTotal = 0;
        int ramUsed = 0;
        bool alive = true;

        std::vector<TaskId> runningTasks;

        int freeCpu() const { return cpuTotal - cpuUsed; }
        int freeRam() const { return ramTotal - ramUsed; }
    };

    struct Task {
        TaskId id = -1;
        int cpuReq = 0;
        int ramReq = 0;
        double duration = 0.0;

        TaskState state = TaskState::Pending;

        std::optional<NodeId> assignedNode = std::nullopt;

        double startTime = 0.0;
        double finishTime = 0.0;
    };

}
