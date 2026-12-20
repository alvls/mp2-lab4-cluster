#ifndef TCLUSTER_H
#define TCLUSTER_H

#include "queue.h"

const int MaxProcessorCount = 64;

class TCluster
{
  TQueue<int> waitingQueue;
  int processorCount;
  int processors[MaxProcessorCount] = {};

  int ticks = 0;
  int generatedTasks = 0;
  int rejectedTasks = 0;
  int completedTasks = 0;
  int busyProcessors = 0;
  int clusterIdleTicks = 0;
  long long processorIdleTicks = 0;

public:
  TCluster(int processorCount, int queueSize)
    : waitingQueue(queueSize), processorCount(processorCount)
  {
    if (processorCount < 1 || processorCount > MaxProcessorCount)
      throw std::out_of_range("TCluster: invalid processor count");
  }

  void Tick(int duration = 0)
  {
    if (duration < 0)
      throw std::invalid_argument("TCluster: negative task duration");

    for (int i = 0; i < processorCount; ++i)
    {
      if (processors[i] > 0)
      {
        --processors[i];
        if (processors[i] == 0)
          ++completedTasks;
      }
    }

    if (duration > 0)
    {
      ++generatedTasks;
      if (waitingQueue.IsFull())
        ++rejectedTasks;
      else
        waitingQueue.Push(duration);
    }

    busyProcessors = 0;
    for (int i = 0; i < processorCount; ++i)
    {
      if (processors[i] == 0 && !waitingQueue.IsEmpty())
        processors[i] = waitingQueue.Pop();
      if (processors[i] > 0)
        ++busyProcessors;
    }

    ++ticks;
    if (busyProcessors == 0)
      ++clusterIdleTicks;
    processorIdleTicks += processorCount - busyProcessors;
  }

  int GetGeneratedTasks() const { return generatedTasks; }
  int GetRejectedTasks() const { return rejectedTasks; }
  int GetCompletedTasks() const { return completedTasks; }
  int GetBusyProcessors() const { return busyProcessors; }
  int GetQueueSize() const { return waitingQueue.Size(); }
  int GetUnfinishedTasks() const { return busyProcessors + waitingQueue.Size(); }
  int GetClusterIdleTicks() const { return clusterIdleTicks; }
  long long GetProcessorIdleTicks() const { return processorIdleTicks; }

  double GetAverageLoad() const
  {
    if (ticks == 0)
      return 0.0;

    long long total = 1LL * processorCount * ticks;
    return 100.0 * (total - processorIdleTicks) / total;
  }
};

#endif
