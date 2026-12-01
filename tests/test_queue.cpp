#include <gtest/gtest.h>
#include "TaskQueue.h"

TEST(QueueTests, PushAndPop) {
    TaskQueue<int> q(3);
    q.push(10);
    q.push(20);
    EXPECT_EQ(q.peek(), 10);
    EXPECT_EQ(q.pop(), 10);
    EXPECT_EQ(q.pop(), 20);
}

TEST(QueueTests, EmptyAndFull) {
    TaskQueue<int> q(2);
    EXPECT_TRUE(q.isEmpty());
    q.push(1);
    q.push(2);
    EXPECT_TRUE(q.isFull());
    EXPECT_THROW(q.push(3), std::overflow_error);
}

TEST(QueueTests, InvalidSize) {
    EXPECT_THROW(TaskQueue<int> q(0), std::invalid_argument);
    EXPECT_THROW(TaskQueue<int> q(51), std::invalid_argument);
}
