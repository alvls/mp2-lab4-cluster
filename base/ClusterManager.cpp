#include "ClusterManager.h"
#include <iostream>

using namespace std;

ClusterManager::ClusterManager(int nodes, double l) : cluster(nodes), gen(rd()), dis(0.0, 1.0), completedTasks(0), failedTasks(0), totalTasks(0), totalLoad(0.0), totalTicks(0) {}

void ClusterManager::generateTasks(int k, double L)
{
  for (int i = 0; i < k; ++i)
    if (dis(gen) < L)
    {
      uniform_int_distribution<int> durationDis(1, 10);
      uniform_int_distribution<int> nodesDis(1, cluster.getTotalNodes());
      int t = durationDis(gen);
      int p = nodesDis(gen);
      taskQueue.addTask(Task(t, p));
      ++totalTasks;
    }
}

void ClusterManager::processTasks()
{
  vector<Task> remainingTasks;
  for (auto& task : runningTasks)
  {
    --task.duration;
    if (task.duration > 0)
      remainingTasks.push_back(task);
    else
    {
      cluster.releaseNodes(task.nodesRequired);
      ++completedTasks;
    }
  }
  runningTasks = move(remainingTasks);
  while (!taskQueue.isEmpty())
  {
    Task task = taskQueue.getNextTask();
    if (cluster.canAllocate(task.nodesRequired))
    {
      cluster.allocateNodes(task.nodesRequired);
      runningTasks.push_back(task);
    }
    else
      ++failedTasks;
  }
  totalLoad += static_cast<double>(cluster.getBusyNodes()) / cluster.getTotalNodes();
  ++totalTicks;
}

void ClusterManager::printStatistics()
{
  cout << "Система отработала: " << totalTicks << " тактов.\n";
  cout << "Выполнено задач: " << completedTasks << "\n";
  cout << "Невыполнено задач: " << failedTasks << "\n";
  cout << "Общее количество задач: " << totalTasks << "\n";
  cout << "Процент загрузки кластера: " << (totalLoad / totalTicks) * 100 << "%\n";
}

void ClusterManager::visualizeCluster()
{
  int busyNodes = cluster.getBusyNodes();
  int totalNodes = cluster.getTotalNodes();
  cout << "Кластер: [";
  for (int i = 0; i < totalNodes; ++i)
  {
    if (i < busyNodes)
      cout << "#";
    else
      cout << ".";
  }
  cout << "]\n";
}