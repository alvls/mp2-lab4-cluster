#include "../include/Cluster.h"
#include <cstdlib>  
#include <ctime>   
#include <stdexcept>
#include <vector>

Cluster::Cluster(int serverCount, int queueSize) : queue(queueSize) {
    if (serverCount < 1 || serverCount > 64)
        throw std::invalid_argument("Количество серверов должно быть от 1 до 64");
    if (queueSize < 5 || queueSize > 50)
        throw std::invalid_argument("Размер очереди должен быть от 5 до 50");
    servers.resize(serverCount);
    
    srand(static_cast<unsigned int>(time(nullptr)));
}

void Cluster::setSpawnChance(double chance) {
    if (chance < 0.0 || chance > 1.0)
        throw std::invalid_argument("Вероятность должна быть от 0 до 1");
    spawnChance = chance;
}

int Cluster::countFreeServers() const {
    int free = 0;
    for (const auto& s : servers) {
        if (s.timeLeft == 0) free++;
    }
    return free;
}

void Cluster::generateRandomTask() {

    double roll = static_cast<double>(rand()) / RAND_MAX;

    if (roll < spawnChance) {

        int time = rand() % 5 + 1;

        int serversNeeded = rand() % 2 + 1;
        addTask(time, serversNeeded);
    }
}

void Cluster::addTask(int execTime, int neededServers) {
    createdCount++;
    WorkTask t{lastTaskId++, execTime, neededServers};

    if (queue.isFull()) {
        rejectedCount++; 
    } else {
        queue.push(t);
        currentQueueSize++;
    }
}

void Cluster::assignTasksToServers() {
    while (!queue.isEmpty()) {
        WorkTask t = queue.peek();


        if (countFreeServers() >= t.requiredServers) {
            queue.pop();
            currentQueueSize--;

            int assigned = 0;
            for (auto& s : servers) {
                if (s.timeLeft == 0 && assigned < t.requiredServers) {
                    s.timeLeft = t.executionTime;
                    s.taskId = t.taskId; 
                    assigned++;
                }
            }
        } else {

            break;
        }
    }
}

void Cluster::simulate(int ticks) {
    if (ticks < 10 || ticks > 1000)
        throw std::invalid_argument("Время симуляции должно быть от 10 до 1000");

    totalTicksCount = ticks;
    busyServerTicks = 0;
    idleTicksCount = 0;


    std::vector<int> finishedTasks;

    for (int tick = 0; tick < ticks; ++tick) {
    
        for (auto& s : servers) {
            if (s.timeLeft > 0) {
                s.timeLeft--;
                busyServerTicks++;
                
  
                if (s.timeLeft == 0) {
    
                    bool alreadyCounted = false;
                    for (int id : finishedTasks) {
                        if (id == s.taskId) { 
                            alreadyCounted = true; 
                            break; 
                        }
                    }
                    
                    if (!alreadyCounted) {
                        completedCount++;
                        finishedTasks.push_back(s.taskId);
                    }
                    s.taskId = -1; 
                }
            }
        }

        generateRandomTask();

        assignTasksToServers();

        bool clusterWasIdle = true;
        for (const auto& s : servers) {
            if (s.timeLeft > 0) {
                clusterWasIdle = false;
                break;
            }
        }
        if (clusterWasIdle && queue.isEmpty()) {
            idleTicksCount++;
        }
    }
}

double Cluster::getAverageLoad() const {
    if (totalTicksCount == 0) return 0.0;
    int totalPossible = totalTicksCount * servers.size();
    return (static_cast<double>(busyServerTicks) / totalPossible) * 100.0;
}