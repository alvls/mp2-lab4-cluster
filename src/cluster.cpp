#include "cluster.h"

#include <algorithm>
#include <stdexcept>

Cluster::Cluster(int nodeCount, std::size_t queueCapacity)
  : nodes(nodeCount), freeNodes(nodeCount), waiting(queueCapacity)
{
  if (nodes < 1)
    throw std::invalid_argument("Node count must be positive");
}

bool Cluster::addTask(const Task& task)
{
  if (task.nodes < 1 || task.nodes > nodes || task.time < 1)
    throw std::invalid_argument("Invalid task");
  bool added = waiting.push(task);
  ++total;
  if (!added)
    ++refused;
  return added;
}

TickResult Cluster::tick(const std::function<std::optional<Task>()>& nextTask)
{
  TickResult result{};
  for (Task& task : running)
  {
    --task.time;
    if (task.time == 0)
    {
      freeNodes += task.nodes;
      ++result.finished;
    }
  }
  running.erase(std::remove_if(running.begin(), running.end(),
    [](const Task& task) { return task.time == 0; }), running.end());
  completed += result.finished;

  if (nextTask)
  {
    std::optional<Task> task = nextTask();
    if (task)
    {
      ++result.arrived;
      if (!addTask(*task))
        ++result.refused;
    }
  }

  std::size_t count = waiting.size();
  for (std::size_t i = 0; i < count; ++i)
  {
    const Task& task = waiting.front();
    if (task.nodes > freeNodes)
    {
      waiting.rotate();
      continue;
    }
    running.push_back(task);
    freeNodes -= task.nodes;
    waiting.pop();
    ++result.started;
  }

  result.waiting = waiting.size();
  result.busyNodes = nodes - freeNodes;
  if (result.busyNodes == 0)
    ++idleTicks;
  busyTime += result.busyNodes;
  ++ticks;
  return result;
}

ClusterStats Cluster::stats() const
{
  double load = 0.0;
  if (ticks > 0)
    load = 100.0 * busyTime / (static_cast<double>(nodes) * ticks);
  return {ticks, total, refused, completed, idleTicks, waiting.size(), running.size(), load};
}
