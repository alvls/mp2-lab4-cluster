#ifndef __TCLUSTER_H__
#define __TCLUSTER_H__

#include <vector>
#include <random>
#include "tqueue.h"

struct TTask {
    int id;
    int time;
};

class TCluster {
private:
    struct TServer {
        bool is_busy = false;
        int remaining_time = 0;
        int current_task = -1;
    };

    std::vector<TServer> servers;
    TQueue<TTask> queue;
    std::mt19937 generator{ std::random_device{}() };

    double tr = 0.6;
    int next_task_id = 1;

    int total_tasks = 0;
    int rejected_tasks = 0;
    int completed_tasks = 0;
    int tasks_in_queue = 0;
    int idle_ticks = 0;
    int total_ticks = 0;
    int busy_processor_ticks = 0;

    int CountFreeServers() const;
    void GenerateTask();
    void StepCheckRunning();
    void StepGenerate();
    void StepQueue();
    void StepStats();
    void PrintTickStats(int tick) const;

public:
    TCluster(int server_count, int max_queue_size);
    void SetProbability(double p);
    void Simulate(int ticks);
    void AddTask(int task_id, int execution_time);
    void PrintStats() const;

    int GetTotalTasks() const;
    int GetCompletedTasks() const;
    int GetRejectedTasks() const;
    int GetTasksInQueue() const;
    int GetIdleTicks() const;
    double GetAverageLoad() const;
};
#endif
