#pragma once

#include "entities.h"
#include "cluster_state.h"
#include <optional>
#include <vector>
#include <limits>

namespace cluster {

    class Scheduler {
    public:
        virtual ~Scheduler() = default;
        virtual std::optional<NodeId> chooseNode(const Task& task, const ClusterState& state) const = 0;
    };

    class FirstFitScheduler : public Scheduler {
    public:
        std::optional<NodeId> chooseNode(const Task& task, const ClusterState& state) const override {
            for (const auto& node : state.getNodes()) {
                if (state.canFit(node.id, task)) {
                    return node.id;
                }
            }
            return std::nullopt;
        }
    };

    class BestFitScheduler : public Scheduler {
    public:
        std::optional<NodeId> chooseNode(const Task& task, const ClusterState& state) const override {
            std::optional<NodeId> bestNode = std::nullopt;
            int minRemainingCpu = std::numeric_limits<int>::max();

            for (const auto& node : state.getNodes()) {
                if (state.canFit(node.id, task)) {
                    int remainingCpu = node.freeCpu() - task.cpuReq;
                    if (remainingCpu < minRemainingCpu) {
                        minRemainingCpu = remainingCpu;
                        bestNode = node.id;
                    }
                }
            }
            return bestNode;
        }
    };

    class WorstFitScheduler : public Scheduler {
    public:
        std::optional<NodeId> chooseNode(const Task& task, const ClusterState& state) const override {
            std::optional<NodeId> worstNode = std::nullopt;
            int maxRemainingCpu = -1;

            for (const auto& node : state.getNodes()) {
                if (state.canFit(node.id, task)) {
                    int remainingCpu = node.freeCpu() - task.cpuReq;
                    if (remainingCpu > maxRemainingCpu) {
                        maxRemainingCpu = remainingCpu;
                        worstNode = node.id;
                    }
                }
            }
            return worstNode;
        }
    };

    class RoundRobinScheduler : public Scheduler {
    private:
        mutable std::size_t currentIndex = 0;

    public:
        std::optional<NodeId> chooseNode(const Task& task, const ClusterState& state) const override {
            const auto& nodes = state.getNodes();
            if (nodes.empty()) return std::nullopt;

            std::size_t nodesCount = nodes.size();

            for (std::size_t i = 0; i < nodesCount; ++i) {
                std::size_t idx = (currentIndex + i) % nodesCount;
                const auto& node = nodes[idx];

                if (state.canFit(node.id, task)) {
                    currentIndex = (idx + 1) % nodesCount;
                    return node.id;
                }
            }
            return std::nullopt;
        }
    };

}