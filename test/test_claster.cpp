#include "../sln/TClaster.h"
#include "../samples/TClaster.cpp"
#include <gtest.h>

TEST(TCluster, CanCreateCluster) {
    ASSERT_NO_THROW(TCluster cluster(4, 10));
}

TEST(TCluster, CanCreateMinCluster) {
    ASSERT_NO_THROW(TCluster cluster(1, 5));
}

TEST(TCluster, CanCreateMaxCluster) {
    ASSERT_NO_THROW(TCluster cluster(64, 50));
}

TEST(TCluster, InvalidMinServerCount) {
    ASSERT_ANY_THROW(TCluster cluster(0, 10));
}

TEST(TCluster, InvalidMaxServerCount) {
    ASSERT_ANY_THROW(TCluster cluster(65, 10));
}

TEST(TCluster, InvalidMinQueueSize) {
    ASSERT_ANY_THROW(TCluster cluster(4, 4));
}

TEST(TCluster, InvalidMaxQueueSize) {
    ASSERT_ANY_THROW(TCluster cluster(4, 51));
}

TEST(TCluster, InvalidMinTicks) {
    TCluster cluster(4, 10);
    ASSERT_ANY_THROW(cluster.Simulate(9));
}

TEST(TCluster, InvalidMaxTicks) {
    TCluster cluster(4, 10);
    ASSERT_ANY_THROW(cluster.Simulate(1001));
}

TEST(TCluster, InvalidProbability) {
    TCluster cluster(4, 10);

    ASSERT_ANY_THROW(cluster.SetProbability(-0.1));
    ASSERT_ANY_THROW(cluster.SetProbability(1.1));
}

// Проверка добавления задачи

TEST(TCluster, CanAddTask) {
    TCluster cluster(4, 10);

    cluster.AddTask(1, 5, 2);

    ASSERT_EQ(cluster.GetTotalTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 1);
    ASSERT_EQ(cluster.GetRejectedTasks(), 0);
}

// Проверка переполнения очереди

TEST(TCluster, QueueOverflow) {
    TCluster cluster(4, 5);

    for (int i = 1; i <= 6; i++) {
        cluster.AddTask(i, 5, 1);
    }

    ASSERT_EQ(cluster.GetTotalTasks(), 6);
    ASSERT_EQ(cluster.GetTasksInQueue(), 5);
    ASSERT_EQ(cluster.GetRejectedTasks(), 1);
}

// Проверка завершения задачи

TEST(TCluster, TaskCompletion) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 5, 1);
    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetCompletedTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 0);
}

// Проверка задачи на нескольких процессорах

TEST(TCluster, MultipleServers) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 10, 4);
    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetCompletedTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 0);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 100.0);
}

// Проверка простоя

TEST(TCluster, IdleCluster) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetTotalTasks(), 0);
    ASSERT_EQ(cluster.GetCompletedTasks(), 0);
    ASSERT_EQ(cluster.GetIdleTicks(), 10);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 0.0);
}

// Проверка средней загрузки

TEST(TCluster, AverageLoad) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 5, 2);
    cluster.Simulate(10);

    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 25.0);
    ASSERT_EQ(cluster.GetIdleTicks(), 5);
}

// Проверка незавершенной задачи

TEST(TCluster, UnfinishedTask) {
    TCluster cluster(1, 5);
    cluster.SetProbability(0);

    cluster.AddTask(1, 15, 1);
    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetTotalTasks(), 1);
    ASSERT_EQ(cluster.GetCompletedTasks(), 0);
    ASSERT_EQ(cluster.GetTasksInQueue(), 0);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 100.0);
}

// Проверка порядка очереди FIFO

TEST(TCluster, FIFO) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 10, 2);
    cluster.AddTask(2, 5, 4);
    cluster.AddTask(3, 1, 1);

    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetCompletedTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 2);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 50.0);
}