#pragma once
#include <vector>
#include "TaskQueue.h"

struct WorkTask {
    int taskId;
    int executionTime;
    int requiredServers;
};

class Cluster {
private:
    struct Server {
        int timeLeft = 0; 
        int taskId = -1;  
    };

    std::vector<Server> servers;
    TaskQueue<WorkTask> queue;

    double spawnChance = 0.5; 
    int lastTaskId = 1;

    
    int createdCount = 0;
    int rejectedCount = 0;
    int completedCount = 0;
    int currentQueueSize = 0;
    int idleTicksCount = 0;
    int busyServerTicks = 0;
    int totalTicksCount = 0;

    int countFreeServers() const;
    void generateRandomTask();
    void assignTasksToServers();

public:
    Cluster(int serverCount, int queueSize);
    void setSpawnChance(double chance);
    void addTask(int execTime, int neededServers);
    void simulate(int ticks);


    int getCreatedCount() const { return createdCount; }
    int getRejectedCount() const { return rejectedCount; }
    int getCompletedCount() const { return completedCount; }
    int getQueueSize() const { return currentQueueSize; }
    int getIdleTicks() const { return idleTicksCount; }
    double getAverageLoad() const;
};