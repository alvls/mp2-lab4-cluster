#include "simulator.h"

#include <iostream>
#include <iomanip>

namespace cluster {

    Simulator::Simulator(const SimConfig& config)
        : config_(config), rng_(config.seed) {

        cpuDist_ = std::uniform_int_distribution<int>(config.minCpuReq, config.maxCpuReq);
        ramDist_ = std::uniform_int_distribution<int>(config.minRamReq, config.maxRamReq);
        durationDist_ = std::uniform_real_distribution<double>(config.minDuration, config.maxDuration);
        arrivalDist_ = std::exponential_distribution<double>(config.arrivalRate);

        for (int i = 0; i < config_.numNodes; ++i) {
            Node n;
            n.id = i;
            n.cpuTotal = config_.cpuPerNode;
            n.ramTotal = config_.ramPerNode;
            n.alive = true;
            state_.addNode(n);
        }

        if (config_.schedulerName == "FirstFit") scheduler_ = std::make_unique<FirstFitScheduler>();
        else if (config_.schedulerName == "BestFit") scheduler_ = std::make_unique<BestFitScheduler>();
        else if (config_.schedulerName == "WorstFit") scheduler_ = std::make_unique<WorstFitScheduler>();
        else if (config_.schedulerName == "RoundRobin") scheduler_ = std::make_unique<RoundRobinScheduler>();
        else {
            std::cerr << "Unknown scheduler. Using FirstFit by default.\n";
            scheduler_ = std::make_unique<FirstFitScheduler>();
        }

        scheduleNextArrival();
    }

    void Simulator::pushEvent(EventType type, double time, TaskId taskId, NodeId nodeId) {
        eventQueue_.push({ time, type, taskId, nodeId, eventSequence_++ });
    }

    void Simulator::scheduleNextArrival() {
        double nextArrivalTime = currentTime_ + arrivalDist_(rng_);
        if (nextArrivalTime <= config_.horizon) {
            pushEvent(EventType::TaskArrival, nextArrivalTime);
        }
    }

    void Simulator::run() {
        while (!eventQueue_.empty()) {
            Event ev = eventQueue_.top();

            if (ev.time > config_.horizon) break;

            eventQueue_.pop();
            currentTime_ = ev.time;

            switch (ev.type) {
            case EventType::TaskArrival:  handleTaskArrival(ev); break;
            case EventType::TaskFinished: handleTaskFinished(ev); break;
            case EventType::NodeFailed:   handleNodeFailed(ev); break;
            }
        }
    }

    void Simulator::handleTaskArrival(const Event& ev) {
        Task t;
        t.id = nextTaskId_++;
        t.cpuReq = cpuDist_(rng_);
        t.ramReq = ramDist_(rng_);
        t.duration = durationDist_(rng_);

        totalArrived_++;

        state_.addTask(t);

        trySchedulePendingTasks();

        scheduleNextArrival();
    }

    void Simulator::handleTaskFinished(const Event& ev) {
        state_.finishTask(ev.taskId, currentTime_);
        totalFinished_++;

        trySchedulePendingTasks();
    }

    void Simulator::handleNodeFailed(const Event& ev) {
        state_.markNodeDead(ev.nodeId, currentTime_);
        std::cout << "[Time " << std::fixed << std::setprecision(1) << currentTime_
            << "] Node " << ev.nodeId << " FAILED!\n";

        trySchedulePendingTasks();
    }

    void Simulator::trySchedulePendingTasks() {
        auto pending = state_.getPendingTasks();

        for (TaskId taskId : pending) {
            const Task* task = state_.getTask(taskId);
            if (!task || task->state != TaskState::Pending) continue;

            std::optional<NodeId> targetNode = scheduler_->chooseNode(*task, state_);

            if (targetNode.has_value()) {
                if (state_.tryPlace(taskId, targetNode.value(), currentTime_)) {
                    double finishTime = currentTime_ + task->duration;
                    pushEvent(EventType::TaskFinished, finishTime, taskId);
                }
            }
        }
    }

    void Simulator::printMetrics() const {
        std::cout << "\n=== Simulation Metrics ===\n";
        std::cout << "Scheduler: " << config_.schedulerName << "\n";
        std::cout << "Total tasks arrived: " << totalArrived_ << "\n";
        std::cout << "Total tasks finished: " << totalFinished_ << "\n";

        int pendingCount = state_.getPendingTasks().size();
        std::cout << "Tasks left in pending queue: " << pendingCount << "\n";

        // Проверка инвариантов
        std::string err;
        if (state_.checkInvariants(&err)) {
            std::cout << "Cluster state invariants: OK\n";
        }
        else {
            std::cout << "INVARIANT VIOLATION: " << err << "\n";
        }
        std::cout << "==========================\n";
    }

}