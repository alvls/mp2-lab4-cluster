#ifndef CLUSTER_H
#define CLUSTER_H

#include <cstddef>
#include <functional>
#include <optional>
#include <vector>
#include "queue.h"
#include "task.h"

struct TickResult
{
  int busyNodes;
  int arrived;
  int refused;
  int started;
  int finished;
  std::size_t waiting;
};

struct ClusterStats
{
  long long ticks;
  long long total;
  long long refused;
  long long completed;
  long long idleTicks;
  std::size_t waiting;
  std::size_t running;
  double load;
};

class Cluster
{
  int nodes;
  int freeNodes;
  TQueue<Task> waiting;
  std::vector<Task> running;
  long long ticks = 0;
  long long total = 0;
  long long refused = 0;
  long long completed = 0;
  long long idleTicks = 0;
  long long busyTime = 0;

public:
  Cluster(int nodeCount, std::size_t queueCapacity);
  bool addTask(const Task& task);
  TickResult tick(const std::function<std::optional<Task>()>& nextTask = {});
  ClusterStats stats() const;
};

#endif
