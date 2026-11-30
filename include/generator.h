#ifndef GENERATOR_H
#define GENERATOR_H

#include <optional>
#include <random>
#include "task.h"

class TaskGenerator
{
  int nodes;
  double threshold;
  int minTime;
  int maxTime;
  std::mt19937 engine;

public:
  TaskGenerator(int nodes, double threshold, int minTime, int maxTime, unsigned int seed);
  std::optional<Task> next();
};

#endif
