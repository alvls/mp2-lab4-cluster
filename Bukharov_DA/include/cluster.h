#pragma once

#include <vector>
#include <random>
#include "queue.h"

using namespace std;


struct TTask
{
    int nodes;    
    int ticksLeft; 
    TTask(int _nodes = 1, int _ticks = 1) : nodes(_nodes), ticksLeft(_ticks) {}
};

struct TClusterStats
{
    int generatedTasks = 0;  
    int rejectedTasks = 0;  
    int completedTasks = 0;
    int uncompletedTasks = 0;
    int queuedTasks = 0;    
    int idleTicks = 0;  
    double avgLoad = 0.0;   
};

class TCluster
{
private:
    int totalTicks;    
    int totalNodes;       
    int queueSize;  
    double alpha;             // Порог появления задачи из [0, 1)

    int freeNodes;         
    TQueue<TTask> taskQueue; 
    vector<TTask> activeTasks; 

    TClusterStats stats;
    long long totalBusyNodesTicks; 

    mt19937 gen;     

public:
    TCluster(int _T, int _P, int _Q, double _alpha, unsigned int seed = random_device{}());

    void Step();             
    void Run();             

    TClusterStats GetStats() const;
    int GetFreeNodes() const { return freeNodes; }
    int GetQueueCount() const { return taskQueue.GetSize(); }
};