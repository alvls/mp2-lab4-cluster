#include "queue.h"
#include "gtest.h"

#include <memory>
#include <string>

TEST(Queue, CapacityMustBePositive)
{
  EXPECT_THROW(TQueue<int>(0), std::invalid_argument);
}

TEST(Queue, NewQueueIsEmpty)
{
  TQueue<int> q(5);
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(0u, q.size());
}

TEST(Queue, FrontOfEmptyQueueThrows)
{
  const TQueue<int> q(5);
  EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(Queue, CannotPopAnEmptyQueue)
{
  TQueue<int> q(5);
  EXPECT_THROW(q.pop(), std::out_of_range);
  EXPECT_TRUE(q.empty());
}

TEST(Queue, ReadingFrontDoesNotRemoveIt)
{
  TQueue<int> q(5);
  q.push(12);
  q.push(7);
  const TQueue<int>& values = q;
  EXPECT_EQ(12, values.front());
  EXPECT_EQ(12, values.front());
  EXPECT_EQ(2u, values.size());
}

TEST(Queue, KeepsArrivalOrderWhenPushAndPopAlternate)
{
  TQueue<int> q(5);
  q.push(4);
  q.push(2);
  EXPECT_EQ(4, q.front());
  q.pop();
  q.push(4);
  q.push(7);
  for (int value : {2, 4, 7})
  {
    ASSERT_FALSE(q.empty());
    EXPECT_EQ(value, q.front());
    q.pop();
  }
  EXPECT_EQ(0u, q.size());
}

TEST(Queue, CanRefillAfterRemovingLastElement)
{
  TQueue<int> q(5);
  q.push(10);
  q.pop();
  EXPECT_TRUE(q.empty());
  q.push(20);
  EXPECT_EQ(20, q.front());
  EXPECT_EQ(1u, q.size());
}

TEST(Queue, StoresItsOwnCopyOfAValue)
{
  TQueue<std::string> q(5);
  std::string value = "one";
  q.push(value);
  value = "two";
  EXPECT_EQ("one", q.front());
}

TEST(Queue, HandlesLongQueueWithoutLosingValues)
{
  TQueue<int> q(10000);
  for (int i = 0; i < 10000; ++i)
    q.push(i);
  EXPECT_EQ(10000u, q.size());
  for (int i = 0; i < 10000; ++i)
  {
    ASSERT_FALSE(q.empty());
    ASSERT_EQ(i, q.front());
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(Queue, CopyHasIndependentElements)
{
  TQueue<int> source(5);
  source.push(3);
  source.push(5);
  TQueue<int> copy(source);
  source.pop();
  source.push(8);
  ASSERT_EQ(2u, copy.size());
  EXPECT_EQ(3, copy.front());
  copy.pop();
  EXPECT_EQ(5, copy.front());
  copy.pop();
  EXPECT_TRUE(copy.empty());
  EXPECT_EQ(5, source.front());
}

TEST(Queue, CopyOfAnEmptyQueueCanBeFilled)
{
  const TQueue<int> source(5);
  TQueue<int> copy(source);
  copy.push(4);
  EXPECT_TRUE(source.empty());
  EXPECT_EQ(4, copy.front());
}

TEST(Queue, AssignmentReplacesOldElements)
{
  TQueue<int> a(5);
  TQueue<int> b(5);
  a.push(7);
  a.push(8);
  b.push(1);
  b = a;
  a.pop();
  ASSERT_EQ(2u, b.size());
  EXPECT_EQ(7, b.front());
  b.pop();
  EXPECT_EQ(8, b.front());
}

TEST(Queue, AssignmentFromEmptyQueueRemovesOldElements)
{
  TQueue<int> a(5);
  TQueue<int> b(5);
  b.push(9);
  b = a;
  EXPECT_TRUE(b.empty());
  b.push(4);
  EXPECT_TRUE(a.empty());
  EXPECT_EQ(4, b.front());
}

TEST(Queue, SelfAssignmentPreservesOrder)
{
  TQueue<int> q(5);
  q.push(3);
  q.push(4);
  q = q;
  ASSERT_EQ(2u, q.size());
  EXPECT_EQ(3, q.front());
  q.pop();
  EXPECT_EQ(4, q.front());
}

TEST(Queue, PopAndDestructionReleaseStoredValues)
{
  std::weak_ptr<int> first;
  std::weak_ptr<int> last;
  {
    TQueue<std::shared_ptr<int>> q(5);
    q.push(std::make_shared<int>(1));
    first = q.front();
    q.push(std::make_shared<int>(2));
    q.pop();
    EXPECT_TRUE(first.expired());
    last = q.front();
    EXPECT_FALSE(last.expired());
  }
  EXPECT_TRUE(last.expired());
}

TEST(Queue, FullQueueRefusesNewValueAndCanBeRefilled)
{
  TQueue<int> q(2);
  EXPECT_FALSE(q.full());
  EXPECT_TRUE(q.push(1));
  EXPECT_TRUE(q.push(2));
  EXPECT_TRUE(q.full());
  EXPECT_FALSE(q.push(3));
  EXPECT_EQ(2u, q.size());
  EXPECT_EQ(1, q.front());
  q.pop();
  EXPECT_FALSE(q.full());
  EXPECT_TRUE(q.push(3));
  EXPECT_EQ(2, q.front());
  q.pop();
  EXPECT_EQ(3, q.front());
}

TEST(Queue, RotationMovesFrontToTheBackEvenWhenFull)
{
  TQueue<int> q(3);
  q.push(1);
  q.push(2);
  q.push(3);
  q.rotate();
  EXPECT_TRUE(q.full());
  for (int value : {2, 3, 1})
  {
    ASSERT_FALSE(q.empty());
    EXPECT_EQ(value, q.front());
    q.pop();
  }
}

TEST(Queue, RotationHandlesZeroOrOneElement)
{
  TQueue<int> q(2);
  q.rotate();
  EXPECT_TRUE(q.empty());
  q.push(4);
  q.rotate();
  q.push(5);
  EXPECT_EQ(4, q.front());
  q.pop();
  EXPECT_EQ(5, q.front());
}

TEST(Queue, CopyAndAssignmentKeepTheCapacity)
{
  TQueue<int> a(1);
  a.push(2);
  TQueue<int> b(a);
  TQueue<int> c(2);
  c = a;
  EXPECT_FALSE(b.push(3));
  EXPECT_FALSE(c.push(4));
  EXPECT_EQ(2, b.front());
  EXPECT_EQ(2, c.front());
}
