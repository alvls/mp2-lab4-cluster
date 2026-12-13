#ifndef __TCLUSTER_H__
#define __TCLUSTER_H__

#include <vector>
#include <random>
#include "tqueue.h"

struct TTask {
    int id;
    int duration;
};

class TCluster {
private:
    struct TNode {
        bool occupied = false;
        int remaining = 0;
        int task_id = -1;
    };

    struct TStats {
        int total = 0;
        int dropped = 0;
        int finished = 0;
        int in_queue = 0;
        int idle_ticks = 0;
        int busy_ticks = 0;
    };

    std::vector<TNode> nodes;
    TQueue<TTask> task_queue;
    std::mt19937 rng;
    double p_generate = 0.6;
    int next_id = 1;
    
    TStats stats;
    int total_time = 0;

    int CountFreeNodes() const;
    void GenerateNewTask();
    void ProcessRunning();
    void ProcessQueue();
    void UpdateStats();

public:
    TCluster(int nodes_count, int queue_size);
    void SetProbability(double p);
    void Simulate(int ticks);
    void AddTask(int id, int duration);
    void PrintStats() const;

    int GetTotalTasks() const;
    int GetCompletedTasks() const;
    int GetRejectedTasks() const;
    int GetTasksInQueue() const;
    int GetIdleTicks() const;
    double GetAverageLoad() const;
};

#endif