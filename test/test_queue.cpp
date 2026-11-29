#include "gtest.h"
#include "queue.h"

TEST(TQueue, can_create_queue_with_positive_length) {
    ASSERT_NO_THROW(TQueue<int> q(5));
}

TEST(TQueue, throws_when_create_queue_with_non_positive_length) {
    ASSERT_ANY_THROW(TQueue<int> q(0));
    ASSERT_ANY_THROW(TQueue<int> q(-3));
}

TEST(TQueue, can_push_and_pop_elements) {
    TQueue<int> q(3);
    q.Push(10);
    q.Push(20);
    EXPECT_EQ(10, q.Pop());
    EXPECT_EQ(20, q.Pop());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(TQueue, circular_buffer_works_correctly) {
    TQueue<int> q(3);
    q.Push(1);
    q.Push(2);
    q.Push(3);
    EXPECT_TRUE(q.IsFull());
    EXPECT_EQ(1, q.Pop());
    q.Push(4);
    EXPECT_EQ(2, q.Pop());
    EXPECT_EQ(3, q.Pop());
    EXPECT_EQ(4, q.Pop());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(TQueue, throws_when_push_to_full_queue) {
    TQueue<int> q(2);
    q.Push(1);
    q.Push(2);
    ASSERT_ANY_THROW(q.Push(3));
}

TEST(TQueue, throws_when_pop_from_empty_queue) {
    TQueue<int> q(2);
    ASSERT_ANY_THROW(q.Pop());
}
