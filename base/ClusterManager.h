#ifndef CLUSTERMANAGER_H
#define CLUSTERMANAGER_H

#include "Cluster.h"
#include "TaskQueue.h"
#include <random>
#include <vector>

using namespace std;

class ClusterManager
{
private:
  Cluster cluster;
  TaskQueue taskQueue;
  vector<Task> runningTasks;
  int completedTasks;
  int failedTasks;
  int totalTasks;
  double totalLoad;
  int totalTicks;
  random_device rd;
  mt19937 gen;
  uniform_real_distribution<> dis;
public:
  ClusterManager(int nodes, double l);
  void generateTasks(int k, double L);
  void processTasks();
  void printStatistics();
  void visualizeCluster();
  int getTotalTasks() const { return totalTasks; }
  int getFailedTasks() const { return failedTasks; }
};

#endif // CLUSTERMANAGER_H