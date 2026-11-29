#include "../sln/tqueue.h"
#include <gtest.h>

TEST(TQueueTest, Create) { ASSERT_NO_THROW(TQueue<int> q(5)); }
TEST(TQueueTest, BoundarySizes) {
    ASSERT_NO_THROW(TQueue<int> q(1));
    ASSERT_NO_THROW(TQueue<int> q(50));
}
TEST(TQueueTest, WrongSize) {
    ASSERT_ANY_THROW(TQueue<int> q(0));
    ASSERT_ANY_THROW(TQueue<int> q(51));
}
TEST(TQueueTest, Empty) {
    TQueue<int> q(3);
    ASSERT_TRUE(q.is_empty());
    ASSERT_FALSE(q.is_full());
}
TEST(TQueueTest, Push) {
    TQueue<int> q(3);
    q.Push(10);
    ASSERT_FALSE(q.is_empty());
    ASSERT_EQ(q.Peek(), 10);
}
TEST(TQueueTest, Pop) {
    TQueue<int> q(3);
    q.Push(10);
    ASSERT_EQ(q.Pop(), 10);
    ASSERT_TRUE(q.is_empty());
}
TEST(TQueueTest, Peek) {
    TQueue<int> q(3);
    q.Push(7);
    ASSERT_EQ(q.Peek(), 7);
    ASSERT_EQ(q.Pop(), 7);
}
TEST(TQueueTest, FIFO) {
    TQueue<int> q(3);
    q.Push(1); q.Push(2); q.Push(3);
    ASSERT_EQ(q.Pop(), 1);
    ASSERT_EQ(q.Pop(), 2);
    ASSERT_EQ(q.Pop(), 3);
}
TEST(TQueueTest, Full) {
    TQueue<int> q(2);
    q.Push(1); q.Push(2);
    ASSERT_TRUE(q.is_full());
    q.Pop();
    ASSERT_FALSE(q.is_full());
}
TEST(TQueueTest, Overflow) {
    TQueue<int> q(1);
    q.Push(1);
    ASSERT_ANY_THROW(q.Push(2));
    ASSERT_EQ(q.Pop(), 1);
}
TEST(TQueueTest, EmptyPop) {
    TQueue<int> q(3);
    ASSERT_ANY_THROW(q.Pop());
}
TEST(TQueueTest, EmptyPeek) {
    TQueue<int> q(3);
    ASSERT_ANY_THROW(q.Peek());
}
TEST(TQueueTest, CircularQueue) {
    TQueue<int> q(3);
    q.Push(1); q.Push(2); q.Push(3);
    ASSERT_EQ(q.Pop(), 1);
    q.Push(4);
    ASSERT_EQ(q.Pop(), 2);
    ASSERT_EQ(q.Pop(), 3);
    ASSERT_EQ(q.Pop(), 4);
}
TEST(TQueueTest, CopyConstructor) {
    TQueue<int> q(2);
    q.Push(1); q.Push(2);
    TQueue<int> copy(q);
    ASSERT_EQ(copy.Pop(), 1);
    ASSERT_EQ(copy.Pop(), 2);
    ASSERT_EQ(q.Peek(), 1);
}
TEST(TQueueTest, Assignment) {
    TQueue<int> q(2);
    q.Push(1); q.Push(2);
    TQueue<int> copy(1);
    copy = q;
    ASSERT_EQ(copy.Pop(), 1);
    ASSERT_EQ(copy.Pop(), 2);
    ASSERT_EQ(q.Peek(), 1);
}
