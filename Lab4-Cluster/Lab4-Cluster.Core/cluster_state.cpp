#include "cluster_state.h"
#include <algorithm>
#include <cassert>
#include <sstream>

namespace cluster {

    void ClusterState::addNode(const Node& node) {
        nodes_.push_back(node);
    }

    const Node* ClusterState::getNode(NodeId id) const {
        for (const auto& node : nodes_) {
            if (node.id == id) return &node;
        }
        return nullptr;
    }

    Node* ClusterState::getMutableNode(NodeId id) {
        for (auto& node : nodes_) {
            if (node.id == id) return &node;
        }
        return nullptr;
    }

    void ClusterState::addTask(const Task& task) {
        Task newTask = task;
        newTask.state = TaskState::Pending;
        tasks_.emplace(newTask.id, newTask);
        pendingTasks_.push_back(newTask.id);
    }

    const Task* ClusterState::getTask(TaskId id) const {
        auto it = tasks_.find(id);
        if (it != tasks_.end()) return &(it->second);
        return nullptr;
    }

    Task* ClusterState::getMutableTask(TaskId id) {
        auto it = tasks_.find(id);
        if (it != tasks_.end()) return &(it->second);
        return nullptr;
    }

    void ClusterState::removeFromPending(TaskId taskId) {
        auto it = std::find(pendingTasks_.begin(), pendingTasks_.end(), taskId);
        if (it != pendingTasks_.end()) {
            pendingTasks_.erase(it);
        }
    }

    bool ClusterState::canFit(NodeId nodeId, const Task& task) const {
        const Node* node = getNode(nodeId);
        if (!node || !node->alive) return false;
        return (node->freeCpu() >= task.cpuReq) && (node->freeRam() >= task.ramReq);
    }

    bool ClusterState::tryPlace(TaskId taskId, NodeId nodeId, double currentTime) {
        Task* task = getMutableTask(taskId);
        Node* node = getMutableNode(nodeId);

        if (!task || !node) return false;
        if (task->state != TaskState::Pending) return false;
        if (!canFit(nodeId, *task)) return false;

        node->cpuUsed += task->cpuReq;
        node->ramUsed += task->ramReq;
        node->runningTasks.push_back(taskId);

        task->state = TaskState::Running;
        task->assignedNode = nodeId;
        task->startTime = currentTime;

        removeFromPending(taskId);
        return true;
    }

    void ClusterState::finishTask(TaskId taskId, double currentTime) {
        Task* task = getMutableTask(taskId);
        if (!task || task->state != TaskState::Running) return;

        if (task->assignedNode.has_value()) {
            Node* node = getMutableNode(task->assignedNode.value());
            if (node) {
                node->cpuUsed -= task->cpuReq;
                node->ramUsed -= task->ramReq;

                auto it = std::find(node->runningTasks.begin(), node->runningTasks.end(), taskId);
                if (it != node->runningTasks.end()) {
                    node->runningTasks.erase(it);
                }
            }
        }

        task->state = TaskState::Finished;
        task->finishTime = currentTime;
        task->assignedNode = std::nullopt;
    }

    void ClusterState::markNodeDead(NodeId nodeId, double currentTime) {
        Node* node = getMutableNode(nodeId);
        if (!node || !node->alive) return;

        node->alive = false;

        for (TaskId taskId : node->runningTasks) {
            Task* task = getMutableTask(taskId);
            if (task) {
                task->state = TaskState::Pending;
                task->assignedNode = std::nullopt;
                task->startTime = 0.0;
                pendingTasks_.push_back(taskId);
            }
        }

        node->runningTasks.clear();
        node->cpuUsed = 0;
        node->ramUsed = 0;
    }

    bool ClusterState::checkInvariants(std::string* errorMsg) const {
        auto setError = [errorMsg](const std::string& msg) {
            if (errorMsg) *errorMsg = msg;
            return false;
            };

        for (const auto& node : nodes_) {
            if (node.cpuUsed < 0 || node.cpuUsed > node.cpuTotal) {
                return setError("Node " + std::to_string(node.id) + " has invalid CPU usage.");
            }
            if (node.ramUsed < 0 || node.ramUsed > node.ramTotal) {
                return setError("Node " + std::to_string(node.id) + " has invalid RAM usage.");
            }
        }

        for (const auto& pair : tasks_) {
            const Task& task = pair.second;
            if (task.state == TaskState::Running) {
                if (!task.assignedNode.has_value()) {
                    return setError("Running task " + std::to_string(task.id) + " has no assigned node.");
                }
                const Node* n = getNode(task.assignedNode.value());
                if (!n || !n->alive) {
                    return setError("Running task " + std::to_string(task.id) + " is on a dead or missing node.");
                }
            }
            if (task.state == TaskState::Pending && task.assignedNode.has_value()) {
                return setError("Pending task " + std::to_string(task.id) + " is assigned to a node.");
            }
        }

        for (TaskId taskId : pendingTasks_) {
            const Task* t = getTask(taskId);
            if (!t) return setError("Pending queue contains non-existent task " + std::to_string(taskId));
            if (t->state != TaskState::Pending) {
                return setError("Pending queue contains task " + std::to_string(taskId) + " that is not Pending.");
            }
        }

        return true;
    }

} // namespace cluster