#include "cluster.h"
#include "gtest.h"

#include <limits>
#include <stdexcept>

TEST(Cluster, NodeCountAndQueueCapacityMustBePositive)
{
  EXPECT_THROW(Cluster(0, 5), std::invalid_argument);
  EXPECT_THROW(Cluster(-3, 5), std::invalid_argument);
  EXPECT_THROW(Cluster(3, 0), std::invalid_argument);
}

TEST(Cluster, StartsWithEmptyStatistics)
{
  Cluster cluster(4, 5);
  ClusterStats stats = cluster.stats();
  EXPECT_EQ(0, stats.ticks);
  EXPECT_EQ(0, stats.total);
  EXPECT_EQ(0, stats.refused);
  EXPECT_EQ(0, stats.completed);
  EXPECT_EQ(0, stats.idleTicks);
  EXPECT_EQ(0u, stats.running);
  EXPECT_EQ(0u, stats.waiting);
  EXPECT_DOUBLE_EQ(0.0, stats.load);
}

TEST(Cluster, AddedTaskWaitsUntilTheNextTick)
{
  Cluster cluster(2, 5);
  EXPECT_TRUE(cluster.addTask({1, 2}));
  ClusterStats stats = cluster.stats();
  EXPECT_EQ(1, stats.total);
  EXPECT_EQ(1u, stats.waiting);
  EXPECT_EQ(0u, stats.running);
  EXPECT_EQ(0, stats.ticks);
}

TEST(Cluster, RejectsInvalidTasksWithoutChangingQueue)
{
  Cluster cluster(2, 5);
  cluster.addTask({2, 1});
  EXPECT_THROW(cluster.addTask({0, 1}), std::invalid_argument);
  EXPECT_THROW(cluster.addTask({-1, 1}), std::invalid_argument);
  EXPECT_THROW(cluster.addTask({3, 1}), std::invalid_argument);
  EXPECT_THROW(cluster.addTask({1, 0}), std::invalid_argument);
  EXPECT_THROW(cluster.addTask({1, -1}), std::invalid_argument);
  EXPECT_EQ(1, cluster.stats().total);
  EXPECT_EQ(0, cluster.stats().refused);
  EXPECT_EQ(1u, cluster.stats().waiting);
  EXPECT_EQ(1, cluster.tick().started);
}

TEST(Cluster, IdleTicksCountTowardsElapsedTime)
{
  Cluster cluster(5, 5);
  cluster.tick();
  TickResult step = cluster.tick();
  EXPECT_EQ(0, step.busyNodes);
  EXPECT_EQ(0, step.started);
  EXPECT_EQ(0, step.finished);
  EXPECT_EQ(2, cluster.stats().ticks);
  EXPECT_EQ(2, cluster.stats().idleTicks);
  EXPECT_DOUBLE_EQ(0.0, cluster.stats().load);
}

TEST(Cluster, OneTickTaskFinishesAtTheStartOfTheNextTick)
{
  Cluster cluster(4, 5);
  TickResult first = cluster.tick([] { return Task{3, 1}; });
  EXPECT_EQ(1, first.arrived);
  EXPECT_EQ(3, first.busyNodes);
  EXPECT_EQ(1, first.started);
  EXPECT_EQ(0, first.finished);
  EXPECT_EQ(1u, cluster.stats().running);
  EXPECT_EQ(0, cluster.stats().idleTicks);
  EXPECT_DOUBLE_EQ(75.0, cluster.stats().load);

  TickResult second = cluster.tick([&cluster] {
    EXPECT_EQ(1, cluster.stats().completed);
    return Task{4, 1};
  });
  EXPECT_EQ(1, second.finished);
  EXPECT_EQ(1, second.started);
  EXPECT_EQ(4, second.busyNodes);
}

TEST(Cluster, TaskOccupiesNodesForItsFullDuration)
{
  Cluster cluster(3, 5);
  cluster.addTask({3, 3});
  for (int i = 0; i < 3; ++i)
  {
    TickResult step = cluster.tick();
    EXPECT_EQ(3, step.busyNodes);
    EXPECT_EQ(0, step.finished);
    EXPECT_EQ(1u, cluster.stats().running);
  }
  TickResult next = cluster.tick();
  EXPECT_EQ(0, next.busyNodes);
  EXPECT_EQ(1, next.finished);
  EXPECT_EQ(0u, cluster.stats().running);
}

TEST(Cluster, SeveralWaitingTasksCanStartTogetherAndFillTheCluster)
{
  Cluster cluster(5, 5);
  cluster.addTask({2, 2});
  cluster.addTask({3, 2});
  TickResult first = cluster.tick();
  EXPECT_EQ(2, first.started);
  EXPECT_EQ(5, first.busyNodes);
  EXPECT_EQ(0u, first.waiting);
  EXPECT_EQ(2u, cluster.stats().running);
  TickResult second = cluster.tick();
  EXPECT_EQ(0, second.started);
  EXPECT_EQ(0, second.finished);
  EXPECT_DOUBLE_EQ(100.0, cluster.stats().load);
  EXPECT_EQ(2, cluster.tick().finished);
  EXPECT_EQ(2, cluster.stats().completed);
}

TEST(Cluster, SmallerTaskCanStartWhenTheFirstWaitingTaskDoesNotFit)
{
  Cluster cluster(3, 5);
  cluster.addTask({2, 2});
  cluster.addTask({3, 1});
  cluster.addTask({1, 1});
  TickResult first = cluster.tick();
  EXPECT_EQ(2, first.started);
  EXPECT_EQ(3, first.busyNodes);
  EXPECT_EQ(1u, first.waiting);
  TickResult second = cluster.tick();
  EXPECT_EQ(0, second.started);
  EXPECT_EQ(1, second.finished);
  EXPECT_EQ(1u, second.waiting);
  TickResult third = cluster.tick();
  EXPECT_EQ(1, third.started);
  EXPECT_EQ(1, third.finished);
  EXPECT_EQ(3, third.busyNodes);
  EXPECT_EQ(0u, third.waiting);
}

TEST(Cluster, TasksThatDoNotFitKeepTheirRelativeOrder)
{
  Cluster cluster(4, 5);
  cluster.addTask({3, 1});
  cluster.addTask({4, 1});
  cluster.addTask({3, 1});
  cluster.addTask({1, 1});
  EXPECT_EQ(2u, cluster.tick().waiting);
  TickResult second = cluster.tick();
  EXPECT_EQ(4, second.busyNodes);
  EXPECT_EQ(1u, second.waiting);
  EXPECT_EQ(3, cluster.tick().busyNodes);
}

TEST(Cluster, NewlyArrivedTaskGoesBehindAnOlderWaitingTask)
{
  Cluster cluster(2, 5);
  cluster.addTask({2, 1});
  cluster.addTask({2, 2});
  cluster.tick();
  TickResult second = cluster.tick([] { return Task{1, 1}; });
  EXPECT_EQ(2, second.busyNodes);
  EXPECT_EQ(1, second.finished);
  EXPECT_EQ(1u, second.waiting);
}

TEST(Cluster, FullQueueRefusesArrivalBeforeScheduling)
{
  Cluster cluster(2, 1);
  cluster.addTask({2, 1});
  cluster.tick();
  cluster.addTask({2, 1});

  TickResult step = cluster.tick([] { return Task{1, 1}; });
  EXPECT_EQ(1, step.finished);
  EXPECT_EQ(1, step.arrived);
  EXPECT_EQ(1, step.refused);
  EXPECT_EQ(1, step.started);
  EXPECT_EQ(0u, step.waiting);
  EXPECT_EQ(3, cluster.stats().total);
  EXPECT_EQ(1, cluster.stats().refused);
  EXPECT_TRUE(cluster.addTask({1, 1}));
}

TEST(Cluster, ReleasedNodesCanBeUsedWhileAnotherTaskIsStillRunning)
{
  Cluster cluster(4, 5);
  cluster.addTask({3, 1});
  cluster.addTask({1, 3});
  cluster.addTask({3, 1});
  TickResult first = cluster.tick();
  EXPECT_EQ(2, first.started);
  EXPECT_EQ(0, first.finished);
  TickResult second = cluster.tick();
  EXPECT_EQ(1, second.started);
  EXPECT_EQ(4, second.busyNodes);
  EXPECT_EQ(1, second.finished);
  TickResult third = cluster.tick();
  EXPECT_EQ(1, third.busyNodes);
  EXPECT_EQ(1, third.finished);
  EXPECT_EQ(1, cluster.tick().finished);
}

TEST(Cluster, FinalCountsSeparateRefusedCompletedWaitingAndRunning)
{
  Cluster cluster(3, 3);
  cluster.addTask({2, 3});
  cluster.addTask({1, 1});
  cluster.addTask({2, 1});
  EXPECT_FALSE(cluster.addTask({1, 1}));
  cluster.tick();
  cluster.tick();
  ClusterStats stats = cluster.stats();
  EXPECT_EQ(4, stats.total);
  EXPECT_EQ(1, stats.refused);
  EXPECT_EQ(1, stats.completed);
  EXPECT_EQ(1u, stats.waiting);
  EXPECT_EQ(1u, stats.running);
}

TEST(Cluster, AverageUsesAllTicksAndAllNodes)
{
  Cluster cluster(4, 5);
  cluster.tick();
  cluster.addTask({2, 2});
  cluster.addTask({1, 1});
  cluster.tick();
  cluster.tick();
  EXPECT_EQ(1, cluster.stats().idleTicks);
  EXPECT_NEAR(100.0 * (0 + 3 + 2) / (4 * 3), cluster.stats().load, 1e-10);
}

TEST(Cluster, BusyNodeTimeCanExceedTheRangeOfInt)
{
  int nodes = std::numeric_limits<int>::max();
  Cluster cluster(nodes, 5);
  cluster.addTask({nodes, 3});
  cluster.tick();
  cluster.tick();
  cluster.tick();
  EXPECT_EQ(0, cluster.stats().completed);
  EXPECT_DOUBLE_EQ(100.0, cluster.stats().load);
  EXPECT_EQ(1, cluster.tick().finished);
}
