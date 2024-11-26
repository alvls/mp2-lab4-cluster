#include "gtest/gtest.h"
#include "..\base\TaskQueue.h"

using namespace std;

TEST(TaskQueueTest, TestMultipleAddTasks)
{
  TaskQueue queue;
  Task task1(5, 3);
  Task task2(3, 2);
  queue.addTask(task1);
  queue.addTask(task2);
  EXPECT_FALSE(queue.isEmpty());
  EXPECT_EQ(queue.getNextTask().duration, 5);
  EXPECT_EQ(queue.getNextTask().duration, 3);
}

TEST(TaskQueueTest, TestGetFromEmptyQueue)
{
  TaskQueue queue;
  EXPECT_THROW(queue.getNextTask(), runtime_error);
}

TEST(TaskQueueTest, TestIsEmptyAfterAllTasksExtracted)
{
  TaskQueue queue;
  Task task1(5, 3);
  queue.addTask(task1);
  queue.getNextTask();
  EXPECT_TRUE(queue.isEmpty());
}