#pragma once

#include "entities.h"
#include <vector>
#include <unordered_map>
#include <string>

namespace cluster {

    class ClusterState {
    public:
        ClusterState() = default;

        // Управление узлами
        void addNode(const Node& node);
        const std::vector<Node>& getNodes() const { return nodes_; }
        const Node* getNode(NodeId id) const;

        // Управление задачами
        void addTask(const Task& task);
        const std::unordered_map<TaskId, Task>& getTasks() const { return tasks_; }
        const Task* getTask(TaskId id) const;
        const std::vector<TaskId>& getPendingTasks() const { return pendingTasks_; }

        // Основные операции
        bool canFit(NodeId nodeId, const Task& task) const;
        bool tryPlace(TaskId taskId, NodeId nodeId, double currentTime);
        void finishTask(TaskId taskId, double currentTime);
        void markNodeDead(NodeId nodeId, double currentTime);

        // Инварианты
        bool checkInvariants(std::string* errorMsg = nullptr) const;

    private:
        std::vector<Node> nodes_;
        std::unordered_map<TaskId, Task> tasks_;
        std::vector<TaskId> pendingTasks_;

        Node* getMutableNode(NodeId id);
        Task* getMutableTask(TaskId id);
        void removeFromPending(TaskId taskId);
    };

}