#ifndef TCLUSTER_H
#define TCLUSTER_H
#include <vector>
#include <stdexcept>
#include "tqueue.h"

struct TTask {
    int id;
    int time;
    int required_processors;
};

class TCluster {
private:
    struct TProcessor {
        int remaining_time = 0;
        int task_id = -1;
    };
    std::vector<TProcessor> processors;
    TQueue<TTask> queue;
    int next_id = 1;
    double probability = 0.6;
    int total_tasks = 0;
    int tasks_in_queue = 0;
    int completed_tasks = 0;
    int rejected_tasks = 0;
    int idle_ticks = 0;
    int total_ticks = 0;
    int busy_processor_ticks = 0;
    int CountFreeProcessors() const;
    void GenerateTask();
    void DistributeTasks();
public:
    TCluster(int processor_count, int queue_size) : queue(queue_size) {
        if (processor_count < 1 || processor_count > 64)
            throw std::invalid_argument("Wrong processor count");
        if (queue_size < 5 || queue_size > 50)
            throw std::invalid_argument("Wrong queue size");
        processors.resize(processor_count);
    }
    void Simulate(int ticks);
    void AddTask(int id, int time, int required_processors);
    void PrintStats() const;
    void SetProbability(double p);
    int GetTotalTasks() const;
    int GetCompletedTasks() const;
    int GetRejectedTasks() const;
    int GetTasksInQueue() const;
    int GetIdleTicks() const;
    double GetAverageLoad() const;
};
#endif
