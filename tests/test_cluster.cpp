#include <gtest/gtest.h>
#include "tcluster.h"

TEST(ClusterTest, ValidInitialization) {
    EXPECT_NO_THROW(TCluster c(4, 10));
    EXPECT_NO_THROW(TCluster c(1, 5));
    EXPECT_NO_THROW(TCluster c(64, 50));
}

TEST(ClusterTest, InvalidParameters) {
    EXPECT_ANY_THROW(TCluster c(0, 10));
    EXPECT_ANY_THROW(TCluster c(65, 10));
    EXPECT_ANY_THROW(TCluster c(4, 4));
    EXPECT_ANY_THROW(TCluster c(4, 51));
}

TEST(ClusterTest, InvalidTickCount) {
    TCluster c(4, 10);
    EXPECT_ANY_THROW(c.Simulate(0));
    EXPECT_ANY_THROW(c.Simulate(1001));
}

TEST(ClusterTest, InvalidProbability) {
    TCluster c(4, 10);
    EXPECT_ANY_THROW(c.SetProbability(-0.1));
    EXPECT_ANY_THROW(c.SetProbability(1.1));
}

TEST(ClusterTest, QueueOverflowHandling) {
    TCluster c(4, 5);
    for (int i = 0; i < 6; i++) c.AddTask(i, 5);
    EXPECT_EQ(c.GetTotalTasks(), 6);
    EXPECT_EQ(c.GetTasksInQueue(), 5);
    EXPECT_EQ(c.GetRejectedTasks(), 1);
}

TEST(ClusterTest, IdleSimulation) {
    TCluster c(4, 10);
    c.SetProbability(0);
    c.Simulate(10);
    EXPECT_EQ(c.GetTotalTasks(), 0);
    EXPECT_EQ(c.GetIdleTicks(), 10);
    EXPECT_DOUBLE_EQ(c.GetAverageLoad(), 0.0);
}

TEST(ClusterTest, TaskExecution) {
    TCluster c(4, 10);
    c.SetProbability(0);
    c.AddTask(1, 5);
    c.Simulate(10);
    EXPECT_EQ(c.GetCompletedTasks(), 1);
    EXPECT_EQ(c.GetTasksInQueue(), 0);
}

TEST(ClusterTest, LoadCalculation) {
    TCluster c(4, 10);
    c.SetProbability(0);
    c.AddTask(1, 5);
    c.Simulate(10);
    EXPECT_DOUBLE_EQ(c.GetAverageLoad(), 12.5);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}