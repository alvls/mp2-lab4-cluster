#include <gtest/gtest.h>
#include "tcluster.h"

TEST(TCluster, CreateValid) {
    ASSERT_NO_THROW(TCluster c(4, 10));
    ASSERT_NO_THROW(TCluster c(1, 5));
    ASSERT_NO_THROW(TCluster c(64, 50));
}

TEST(TCluster, CreateInvalid) {
    ASSERT_ANY_THROW(TCluster c(0, 10));
    ASSERT_ANY_THROW(TCluster c(65, 10));
    ASSERT_ANY_THROW(TCluster c(4, 4));
    ASSERT_ANY_THROW(TCluster c(4, 51));
}

TEST(TCluster, InvalidTicks) {
    TCluster c(4, 10);
    ASSERT_ANY_THROW(c.Simulate(0));
    ASSERT_ANY_THROW(c.Simulate(1001));
}

TEST(TCluster, InvalidTr) {
    TCluster c(4, 10);
    ASSERT_ANY_THROW(c.SetProbability(-0.1));
    ASSERT_ANY_THROW(c.SetProbability(1.1));
}

TEST(TCluster, QueueOverflow) {
    TCluster c(4, 5);
    for (int i = 0; i < 6; i++) c.AddTask(i, 5);
    ASSERT_EQ(c.GetTotalTasks(), 6);
    ASSERT_EQ(c.GetTasksInQueue(), 5);
    ASSERT_EQ(c.GetRejectedTasks(), 1);
}

TEST(TCluster, IdleCluster) {
    TCluster c(4, 10);
    c.SetProbability(0);
    c.Simulate(10);
    ASSERT_EQ(c.GetTotalTasks(), 0);
    ASSERT_EQ(c.GetIdleTicks(), 10);
    ASSERT_DOUBLE_EQ(c.GetAverageLoad(), 0.0);
}

TEST(TCluster, TaskCompletion) {
    TCluster c(4, 10);
    c.SetProbability(0);
    c.AddTask(1, 5);
    c.Simulate(10);
    ASSERT_EQ(c.GetCompletedTasks(), 1);
    ASSERT_EQ(c.GetTasksInQueue(), 0);
}

TEST(TCluster, AverageLoad) {
    TCluster c(4, 10);
    c.SetProbability(0);
    c.AddTask(1, 5);
    c.Simulate(10);
    ASSERT_DOUBLE_EQ(c.GetAverageLoad(), 12.5);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
