#include "generator.h"
#include "cluster.h"
#include "gtest.h"

#include <limits>
#include <optional>
#include <random>
#include <stdexcept>

TEST(Generator, NodeCountMustBePositive)
{
  EXPECT_THROW(TaskGenerator(0, 0.5, 1, 4, 7), std::invalid_argument);
  EXPECT_THROW(TaskGenerator(-1, 0.5, 1, 4, 7), std::invalid_argument);
}

TEST(Generator, ThresholdMustBeBetweenZeroAndOne)
{
  for (double value : {-0.1, 1.1, std::numeric_limits<double>::quiet_NaN()})
    EXPECT_THROW(TaskGenerator(3, value, 1, 3, 7), std::invalid_argument);
}

TEST(Generator, DurationRangeMustBePositiveAndOrdered)
{
  EXPECT_THROW(TaskGenerator(4, 0.5, 0, 1, 7), std::invalid_argument);
  EXPECT_THROW(TaskGenerator(4, 0.5, 3, 2, 7), std::invalid_argument);
}

TEST(Generator, ThresholdZeroAcceptsTheDrawsForAFixedSeed)
{
  TaskGenerator generator(4, 0.0, 1, 5, 71);
  for (int i = 0; i < 1000; ++i)
    ASSERT_TRUE(generator.next().has_value());
}

TEST(Generator, ThresholdOneNeverProducesTasks)
{
  TaskGenerator generator(4, 1.0, 1, 5, 71);
  for (int i = 0; i < 1000; ++i)
    ASSERT_FALSE(generator.next().has_value());
}

TEST(Generator, DrawMustBeStrictlyGreaterThanThreshold)
{
  std::mt19937 engine(71);
  std::uniform_real_distribution<double> draw(0.0, 1.0);
  double value = draw(engine);
  TaskGenerator equal(4, value, 1, 5, 71);
  TaskGenerator below(4, value / 2, 1, 5, 71);
  EXPECT_FALSE(equal.next().has_value());
  EXPECT_TRUE(below.next().has_value());
}

TEST(Generator, NodeAndDurationRangesIncludeBothEnds)
{
  TaskGenerator generator(3, 0.0, 2, 4, 52);
  bool nodeCounts[4]{};
  bool durations[5]{};
  for (int i = 0; i < 200; ++i)
  {
    std::optional<Task> task = generator.next();
    ASSERT_TRUE(task.has_value());
    ASSERT_GE(task->nodes, 1);
    ASSERT_LE(task->nodes, 3);
    ASSERT_GE(task->time, 2);
    ASSERT_LE(task->time, 4);
    nodeCounts[task->nodes] = true;
    durations[task->time] = true;
  }
  EXPECT_TRUE(nodeCounts[1] && nodeCounts[2] && nodeCounts[3]);
  EXPECT_TRUE(durations[2] && durations[3] && durations[4]);
}

TEST(Generator, CanUseOneNodeAndAFixedDuration)
{
  TaskGenerator generator(1, 0.0, 3, 3, 12);
  for (int i = 0; i < 50; ++i)
  {
    std::optional<Task> task = generator.next();
    ASSERT_TRUE(task.has_value());
    EXPECT_EQ(1, task->nodes);
    EXPECT_EQ(3, task->time);
  }
}

TEST(Generator, EqualSeedsProduceTheSameSequence)
{
  TaskGenerator a(8, 0.6, 1, 6, 123);
  TaskGenerator b(8, 0.6, 1, 6, 123);
  for (int i = 0; i < 100; ++i)
  {
    std::optional<Task> first = a.next();
    std::optional<Task> second = b.next();
    ASSERT_EQ(first.has_value(), second.has_value());
    if (first)
    {
      EXPECT_EQ(first->nodes, second->nodes);
      EXPECT_EQ(first->time, second->time);
    }
  }
}

TEST(Generator, FewerTasksArriveWithAHigherThreshold)
{
  TaskGenerator low(4, 0.1, 1, 2, 13);
  TaskGenerator high(4, 0.9, 1, 2, 13);
  int lowCount = 0;
  int highCount = 0;
  for (int i = 0; i < 2000; ++i)
  {
    lowCount += low.next().has_value();
    highCount += high.next().has_value();
  }
  EXPECT_GT(lowCount, 1700);
  EXPECT_LT(lowCount, 1900);
  EXPECT_GT(highCount, 100);
  EXPECT_LT(highCount, 300);
}

TEST(Simulation, EveryTaskIsAccountedForEvenUnderHeavyLoad)
{
  TaskGenerator generator(5, 0.0, 3, 4, 21);
  Cluster cluster(5, 5);
  long long arrived = 0;
  long long refused = 0;
  long long completed = 0;
  long long idleTicks = 0;
  long long busyTime = 0;
  for (int i = 0; i < 100; ++i)
  {
    TickResult step = cluster.tick([&generator] { return generator.next(); });
    EXPECT_EQ(1, step.arrived);
    EXPECT_GE(step.busyNodes, 0);
    EXPECT_LE(step.busyNodes, 5);
    EXPECT_LE(step.waiting, 5u);
    arrived += step.arrived;
    refused += step.refused;
    completed += step.finished;
    idleTicks += step.busyNodes == 0;
    busyTime += step.busyNodes;
    ClusterStats stats = cluster.stats();
    EXPECT_EQ(arrived, stats.total);
    EXPECT_EQ(refused, stats.refused);
    EXPECT_EQ(completed, stats.completed);
    EXPECT_EQ(idleTicks, stats.idleTicks);
    EXPECT_EQ(arrived - refused - completed, static_cast<long long>(stats.running + stats.waiting));
    EXPECT_NEAR(100.0 * busyTime / (5 * (i + 1)), stats.load, 1e-10);
  }

  EXPECT_GT(refused, 0);
  for (int i = 0; i < 25; ++i)
    cluster.tick();
  EXPECT_EQ(arrived - refused, cluster.stats().completed);
  EXPECT_EQ(0u, cluster.stats().running);
  EXPECT_EQ(0u, cluster.stats().waiting);
}
