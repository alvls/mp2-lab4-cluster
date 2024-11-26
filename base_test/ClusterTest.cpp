#include "gtest/gtest.h"
#include "..\base\Cluster.h"

TEST(ClusterTest, TestAllocateOneNode)
{
  Cluster cluster(10);
  cluster.allocateNodes(1);
  EXPECT_EQ(cluster.getBusyNodes(), 1);
}

TEST(ClusterTest, TestAllocateAllNodes)
{
  Cluster cluster(10);
  cluster.allocateNodes(10);
  EXPECT_EQ(cluster.getBusyNodes(), 10);
}

TEST(ClusterTest, TestReleaseMoreThanAllocatedNodes)
{
  Cluster cluster(10);
  cluster.allocateNodes(5);
  cluster.releaseNodes(10);
  EXPECT_EQ(cluster.getBusyNodes(), 0);
}

TEST(ClusterTest, TestReleaseNodes)
{
  Cluster cluster(10);
  cluster.allocateNodes(5);
  cluster.releaseNodes(3);
  EXPECT_EQ(cluster.getBusyNodes(), 2);
}

TEST(ClusterTest, TestCanAllocateMoreThanAvailableNodes)
{
  Cluster cluster(5);
  EXPECT_FALSE(cluster.canAllocate(6));
  cluster.allocateNodes(5);
  EXPECT_FALSE(cluster.canAllocate(1));
}