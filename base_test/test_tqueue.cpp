#include "queue.h"
#include <gtest.h>
#include <string>

TEST(TQueue, new_queue_is_empty)
{
  TQueue<int> q(3);
  EXPECT_TRUE(q.IsEmpty());
  EXPECT_FALSE(q.IsFull());
  EXPECT_EQ(0, q.Size());
}

TEST(TQueue, throws_on_invalid_size)
{
  EXPECT_THROW(TQueue<int> q(0), std::out_of_range);
  EXPECT_THROW(TQueue<int> q(-1), std::out_of_range);
  EXPECT_THROW(TQueue<int> q(MaxQueueSize + 1), std::out_of_range);
}

TEST(TQueue, front_does_not_remove_element)
{
  TQueue<int> q(2);
  q.Push(10);
  q.Push(20);
  EXPECT_EQ(10, q.Front());
  EXPECT_EQ(2, q.Size());
  EXPECT_EQ(10, q.Pop());
  EXPECT_EQ(20, q.Pop());
  EXPECT_TRUE(q.IsEmpty());
}

TEST(TQueue, reuses_free_cells_in_fifo_order)
{
  TQueue<int> q(3);
  q.Push(1);
  q.Push(2);
  q.Push(3);
  EXPECT_EQ(1, q.Pop());
  EXPECT_EQ(2, q.Pop());
  q.Push(4);
  q.Push(5);
  EXPECT_TRUE(q.IsFull());
  EXPECT_EQ(3, q.Pop());
  EXPECT_EQ(4, q.Pop());
  EXPECT_EQ(5, q.Pop());
}

TEST(TQueue, throws_on_push_to_full_queue)
{
  TQueue<int> q(1);
  q.Push(7);
  EXPECT_THROW(q.Push(8), std::overflow_error);
  EXPECT_EQ(7, q.Pop());
}

TEST(TQueue, throws_on_pop_or_front_from_empty_queue)
{
  TQueue<int> q(2);
  EXPECT_THROW(q.Pop(), std::underflow_error);
  EXPECT_THROW(q.Front(), std::underflow_error);
  EXPECT_TRUE(q.IsEmpty());
}

TEST(TQueue, can_be_reused_after_clear)
{
  TQueue<int> q(2);
  q.Push(1);
  q.Push(2);
  q.Clear();
  EXPECT_TRUE(q.IsEmpty());
  q.Push(3);
  EXPECT_EQ(3, q.Pop());
}

TEST(TQueue, copy_is_independent)
{
  TQueue<std::string> q(2);
  q.Push("a");
  q.Push("b");
  TQueue<std::string> copy(q);
  copy.Pop();
  copy.Push("c");
  EXPECT_EQ("a", q.Pop());
  EXPECT_EQ("b", copy.Pop());
  EXPECT_EQ("c", copy.Pop());
}
