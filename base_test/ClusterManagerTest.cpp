#include "gtest/gtest.h"
#include "..\base\ClusterManager.h"

TEST(ClusterManagerTest, TestGenerateTasksWithZeroL)
{
  ClusterManager manager(10, 0.0);
  manager.generateTasks(5, 0.0);
  EXPECT_EQ(manager.getTotalTasks(), 0);
}

TEST(ClusterManagerTest, TestGenerateTasksWithMaxL)
{
  ClusterManager manager(10, 1.0);
  manager.generateTasks(5, 1.0);
  EXPECT_GT(manager.getTotalTasks(), 0);
}

TEST(ClusterManagerTest, TestClusterOverflow)
{
  ClusterManager manager(5, 0.5);
  manager.generateTasks(10, 0.5);
  manager.processTasks();
  EXPECT_GT(manager.getFailedTasks(), 0);
}

TEST(ClusterManagerTest, TestAllTasksCompleted)
{
  ClusterManager manager(10, 0.5);
  manager.generateTasks(5, 0.5);
  manager.processTasks();
  EXPECT_EQ(manager.getFailedTasks(), 0);
}

TEST(ClusterManagerTest, TestMaxTasksPerTick)
{
  ClusterManager manager(10, 0.5);
  manager.generateTasks(100, 0.5);
  manager.processTasks();
  EXPECT_GT(manager.getTotalTasks(), 50);
}