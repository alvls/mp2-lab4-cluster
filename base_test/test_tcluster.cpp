#include "cluster.h"
#include <gtest.h>

TEST(TCluster, throws_on_invalid_parameters)
{
  EXPECT_THROW(TCluster c(0, 5), std::out_of_range);
  EXPECT_THROW(TCluster c(MaxProcessorCount + 1, 5), std::out_of_range);
  EXPECT_THROW(TCluster c(1, 0), std::out_of_range);
}

TEST(TCluster, new_cluster_has_zero_load)
{
  TCluster c(2, 5);
  EXPECT_EQ(0, c.GetUnfinishedTasks());
  EXPECT_EQ(0, c.GetClusterIdleTicks());
  EXPECT_DOUBLE_EQ(0.0, c.GetAverageLoad());
}

TEST(TCluster, counts_idle_ticks_without_tasks)
{
  TCluster c(3, 5);
  c.Tick();
  c.Tick();
  EXPECT_EQ(0, c.GetGeneratedTasks());
  EXPECT_EQ(2, c.GetClusterIdleTicks());
  EXPECT_EQ(6, c.GetProcessorIdleTicks());
  EXPECT_DOUBLE_EQ(0.0, c.GetAverageLoad());
}

TEST(TCluster, task_runs_for_specified_number_of_ticks)
{
  TCluster c(1, 5);
  c.Tick(2);
  c.Tick();
  EXPECT_EQ(1, c.GetBusyProcessors());
  EXPECT_EQ(0, c.GetCompletedTasks());
  EXPECT_DOUBLE_EQ(100.0, c.GetAverageLoad());
  c.Tick();
  EXPECT_EQ(1, c.GetCompletedTasks());
  EXPECT_EQ(0, c.GetUnfinishedTasks());
  EXPECT_EQ(1, c.GetClusterIdleTicks());
}

TEST(TCluster, computes_average_over_all_processors_and_ticks)
{
  TCluster c(2, 5);
  c.Tick(2);
  c.Tick(1);
  c.Tick();
  EXPECT_EQ(2, c.GetCompletedTasks());
  EXPECT_EQ(1, c.GetClusterIdleTicks());
  EXPECT_EQ(3, c.GetProcessorIdleTicks());
  EXPECT_DOUBLE_EQ(50.0, c.GetAverageLoad());
}

TEST(TCluster, starts_waiting_tasks_in_fifo_order)
{
  TCluster c(1, 5);
  c.Tick(3);
  c.Tick(1);
  c.Tick(4);
  EXPECT_EQ(2, c.GetQueueSize());
  EXPECT_EQ(3, c.GetUnfinishedTasks());
  c.Tick();
  EXPECT_EQ(1, c.GetCompletedTasks());
  EXPECT_EQ(1, c.GetQueueSize());
  c.Tick();
  EXPECT_EQ(2, c.GetCompletedTasks());
  EXPECT_EQ(0, c.GetQueueSize());
  EXPECT_EQ(1, c.GetBusyProcessors());
}

TEST(TCluster, waiting_tasks_do_not_increase_processor_load)
{
  TCluster c(1, 5);
  c.Tick();
  c.Tick(3);
  c.Tick(1);
  EXPECT_EQ(1, c.GetQueueSize());
  EXPECT_DOUBLE_EQ(200.0 / 3, c.GetAverageLoad());
}

TEST(TCluster, rejects_arrival_before_dispatch_when_queue_is_full)
{
  TCluster c(1, 1);
  c.Tick(2);
  c.Tick(1);
  c.Tick(5);
  EXPECT_EQ(3, c.GetGeneratedTasks());
  EXPECT_EQ(1, c.GetRejectedTasks());
  EXPECT_EQ(1, c.GetCompletedTasks());
  EXPECT_EQ(1, c.GetUnfinishedTasks());
  EXPECT_EQ(0, c.GetQueueSize());
  c.Tick();
  EXPECT_EQ(2, c.GetCompletedTasks());
}

TEST(TCluster, negative_duration_does_not_advance_simulation)
{
  TCluster c(1, 5);
  c.Tick(1);
  EXPECT_THROW(c.Tick(-1), std::invalid_argument);
  EXPECT_EQ(0, c.GetCompletedTasks());
  EXPECT_EQ(1, c.GetBusyProcessors());
  EXPECT_DOUBLE_EQ(100.0, c.GetAverageLoad());
}
