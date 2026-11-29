#include "tqueue.h"
#include <gtest.h>

TEST(TQueue, can_create_queue) {
	ASSERT_NO_THROW(TQueue<int> p(10));
}
TEST(TQueue, FIFO) {
	TQueue<int> p(10);
	p.Push(10);
	p.Push(20);
	ASSERT_TRUE(p.Pop() == 10 && p.Pop() == 20);
}
TEST(TQueue, overflow) {
	TQueue<int> p(2);
	p.Push(10);
	p.Push(20);
	ASSERT_ANY_THROW(p.Push(15));
}
TEST(TQueue, devastation) {
	TQueue<int> p(2);
	ASSERT_ANY_THROW(p.Pop());
}