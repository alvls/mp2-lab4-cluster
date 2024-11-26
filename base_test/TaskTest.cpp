#include "gtest/gtest.h"
#include "..\base\Task.h"

TEST(TaskTest, TestTaskCreationWithMinValues)
{
  Task task(1, 1);
  EXPECT_EQ(task.duration, 1);
  EXPECT_EQ(task.nodesRequired, 1);
}

TEST(TaskTest, TestTaskCreationWithMaxValues)
{
  Task task(1000, 100);
  EXPECT_EQ(task.duration, 1000);
  EXPECT_EQ(task.nodesRequired, 100);
}