#include "cluster.h"
#include <stdexcept>

TCluster::TCluster(const SimulationParams& _params, unsigned int seed)
    : params(_params),
    freeProcessors(_params.P > 0 ? _params.P : 1),
    taskQueue(_params.Q >= 5 ? _params.Q : 5),
    rng(seed),
    probDist(0.0, 1.0),
    procDist(1, _params.P > 0 ? _params.P : 1),
    durDist(1, _params.maxTaskDuration > 0 ? _params.maxTaskDuration : 1) {
    ValidateParams(_params);
}


void TCluster::ValidateParams(const SimulationParams& p) const {
    if (p.T < 10 || p.T > 1000) {
        throw std::invalid_argument("T must be in");
    }
    if (p.P < 1 || p.P > 64) {
        throw std::invalid_argument("P must be in");
    }
    if (p.Q < 5 || p.Q > 50) {
        throw std::invalid_argument("Q must be in");
    }
    if (p.tr < 0.0 || p.tr > 1.0) {
        throw std::invalid_argument("tr must be in");
    }
}

void TCluster::UpdateRunningTasks() {
    for (auto it = runningTasks.begin(); it != runningTasks.end(); ) {
        it->remainingTime--;
        if (it->remainingTime <= 0) {
            freeProcessors += it->processorsRequired;
            stats.completed++;
            it = runningTasks.erase(it);
        }
        else {
            ++it;
        }
    }
}

void TCluster::TryGenerateTask(int nextId) {
    double rn = probDist(rng);
    if (rn > params.tr) {
        stats.totalGenerated++;
        TTask newTask(nextId, procDist(rng), durDist(rng));
        if (taskQueue.IsFull()) {
            stats.rejected++;
        }
        else {
            taskQueue.Push(newTask);
        }
    }
}

void TCluster::ProcessQueue() {
    int currentCount = taskQueue.GetCount();
    for (int i = 0; i < currentCount; ++i) {
        TTask task = taskQueue.Pop();
        if (task.processorsRequired <= freeProcessors) {
            freeProcessors -= task.processorsRequired;
            runningTasks.push_back(task);
        }
        else {
            taskQueue.Push(task);
        }
    }
}

SimulationStats TCluster::Run() {
    stats = SimulationStats{};
    freeProcessors = params.P;
    runningTasks.clear();
    while (!taskQueue.IsEmpty()) {
        taskQueue.Pop();
    }

    for (int tick = 1; tick <= params.T; ++tick) {
        UpdateRunningTasks();
        TryGenerateTask(stats.totalGenerated + 1);
        ProcessQueue();

        if (freeProcessors == params.P) {
            stats.idleTicks++;
        }
    }

    stats.uncompleted = static_cast<int>(runningTasks.size());
    stats.leftInQueue = taskQueue.GetCount();

    return stats;
}

bool TCluster::SubmitManualTask(const TTask& task) {
    if (task.processorsRequired > params.P || task.processorsRequired <= 0) {
        throw std::invalid_argument("Invalid processors requirement");
    }
    stats.totalGenerated++;
    if (taskQueue.IsFull()) {
        stats.rejected++;
        return false;
    }
    taskQueue.Push(task);
    return true;
}

void TCluster::StepManual(bool generateTask, TTask manualTask) {
    UpdateRunningTasks();
    if (generateTask) {
        SubmitManualTask(manualTask);
    }
    ProcessQueue();
    if (freeProcessors == params.P) {
        stats.idleTicks++;
    }
    stats.uncompleted = static_cast<int>(runningTasks.size());
    stats.leftInQueue = taskQueue.GetCount();
}
