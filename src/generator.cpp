#include "generator.h"

#include <stdexcept>

TaskGenerator::TaskGenerator(int nodes, double threshold, int minTime,
                             int maxTime, unsigned int seed)
  : nodes(nodes), threshold(threshold),
    minTime(minTime), maxTime(maxTime), engine(seed)
{
  if (nodes < 1 || minTime < 1 || maxTime < minTime)
    throw std::invalid_argument("Invalid generator limits");
  if (!(threshold >= 0.0 && threshold <= 1.0))
    throw std::invalid_argument("Threshold must be between 0 and 1");
}

std::optional<Task> TaskGenerator::next()
{
  std::uniform_real_distribution<double> draw(0.0, 1.0);
  if (draw(engine) <= threshold)
    return std::nullopt;

  std::uniform_int_distribution<int> nodeCount(1, nodes);
  std::uniform_int_distribution<int> duration(minTime, maxTime);
  return Task{nodeCount(engine), duration(engine)};
}
