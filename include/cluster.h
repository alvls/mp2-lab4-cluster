#pragma once
#include <vector>
#include <random>
#include "queue.h"
#include "task.h"

struct SimulationParams {
    int T;          
    int P;          
    int Q;          
    double tr;      
    int maxTaskDuration = 10; 
};

struct SimulationStats {
    int totalGenerated = 0; 
    int rejected = 0;       
    int completed = 0;      
    int uncompleted = 0;    
    int leftInQueue = 0;    
    int idleTicks = 0;      
};

class TCluster {
private:
    SimulationParams params;
    int freeProcessors;
    TQueue<TTask> taskQueue;
    std::vector<TTask> runningTasks;
    SimulationStats stats;

    std::mt19937 rng;
    std::uniform_real_distribution<double> probDist;
    std::uniform_int_distribution<int> procDist;
    std::uniform_int_distribution<int> durDist;

    void ValidateParams(const SimulationParams& p) const;
    void UpdateRunningTasks();
    void TryGenerateTask(int nextId);
    void ProcessQueue();

public:
    explicit TCluster(const SimulationParams& _params, unsigned int seed = std::random_device{}());

    SimulationStats Run();
    SimulationStats GetStats() const { return stats; }

    bool SubmitManualTask(const TTask& task);
    void StepManual(bool generateTask = false, TTask manualTask = TTask());
    int GetFreeProcessors() const { return freeProcessors; }
    int GetQueueCount() const { return taskQueue.GetCount(); }
};
