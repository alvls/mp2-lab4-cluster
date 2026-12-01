#include <gtest/gtest.h>
#include "Cluster.h"

TEST(ClusterTests, ValidCreation) {
    EXPECT_NO_THROW(Cluster c(4, 10));
}

TEST(ClusterTests, InvalidCreation) {
    EXPECT_THROW(Cluster c(0, 10), std::invalid_argument);
    EXPECT_THROW(Cluster c(65, 10), std::invalid_argument);
    EXPECT_THROW(Cluster c(4, 4), std::invalid_argument);
    EXPECT_THROW(Cluster c(4, 51), std::invalid_argument);
}

TEST(ClusterTests, ZeroProbability) {
    Cluster c(2, 10);
    c.setSpawnChance(0.0);
    c.simulate(10);
    EXPECT_EQ(c.getCreatedCount(), 0);
    EXPECT_EQ(c.getIdleTicks(), 10);
}

TEST(ClusterTests, TaskExecution) {
    Cluster c(2, 10);
    c.setSpawnChance(0.0);
    c.addTask(5, 1); 
    c.simulate(10);
    
    EXPECT_EQ(c.getCreatedCount(), 1);
    EXPECT_EQ(c.getCompletedCount(), 1);
}

TEST(ClusterTests, QueueOverflow) {
    Cluster c(2, 5);
    c.setSpawnChance(0.0);
   
    for (int i = 0; i < 6; ++i) {
        c.addTask(10, 1);
    }
    
    EXPECT_EQ(c.getCreatedCount(), 6);
    EXPECT_EQ(c.getRejectedCount(), 1);
    EXPECT_EQ(c.getQueueSize(), 5);
}