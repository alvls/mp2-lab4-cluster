#pragma once

#include "entities.h"
#include "cluster_state.h"
#include "scheduler.h"

#include <queue>
#include <vector>
#include <memory>
#include <random>
#include <string>
#include <iostream>

namespace cluster {

    struct SimConfig {
        unsigned int seed = 42;
        double horizon = 1000.0; // ¬рем€, до которого идет симул€ци€

        // ѕараметры узлов
        int numNodes = 5;
        int cpuPerNode = 100;
        int ramPerNode = 1024;

        // ѕараметры потока задач
        double arrivalRate = 0.5;
        int minCpuReq = 10;
        int maxCpuReq = 50;
        int minRamReq = 128;
        int maxRamReq = 512;
        double minDuration = 5.0;
        double maxDuration = 20.0;

        std::string schedulerName = "FirstFit";
    };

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
        std::size_t sequence;
    };

    struct EventCompare {
        bool operator()(const Event& a, const Event& b) const {
            if (a.time != b.time) return a.time > b.time;
            return a.sequence > b.sequence;
        }
    };

    class Simulator {
    public:
        explicit Simulator(const SimConfig& config);

        void run();

        void printMetrics() const;

    private:
        SimConfig config_;
        ClusterState state_;
        std::unique_ptr<Scheduler> scheduler_;

        std::priority_queue<Event, std::vector<Event>, EventCompare> eventQueue_;
        std::size_t eventSequence_ = 0;

        double currentTime_ = 0.0;
        std::mt19937 rng_;

        std::uniform_int_distribution<int> cpuDist_;
        std::uniform_int_distribution<int> ramDist_;
        std::uniform_real_distribution<double> durationDist_;
        std::exponential_distribution<double> arrivalDist_;

        int totalArrived_ = 0;
        int totalFinished_ = 0;
        int totalFailed_ = 0;
        double totalWaitTime_ = 0.0;

        TaskId nextTaskId_ = 1;

        void scheduleNextArrival();
        void pushEvent(EventType type, double time, TaskId taskId = -1, NodeId nodeId = -1);
        void trySchedulePendingTasks();

        void handleTaskArrival(const Event& ev);
        void handleTaskFinished(const Event& ev);
        void handleNodeFailed(const Event& ev);
    };

}