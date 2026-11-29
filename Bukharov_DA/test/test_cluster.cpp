#include <gtest.h>
#include "queue.h"
#include "cluster.h"

TEST(TQueue, can_create_default_queue)
{
    ASSERT_NO_THROW(TQueue<int> q);
    TQueue<int> q;
    EXPECT_EQ(10, q.GetMaxSize());
    EXPECT_EQ(0, q.GetSize());
    EXPECT_TRUE(q.IsEmpty());
}

TEST(TQueue, can_create_queue_with_custom_size)
{
    ASSERT_NO_THROW(TQueue<int> q(25));
    TQueue<int> q(25);
    EXPECT_EQ(25, q.GetMaxSize());
}

TEST(TQueue, throws_when_create_queue_with_non_positive_size)
{
    ASSERT_ANY_THROW(TQueue<int> q(0));
    ASSERT_ANY_THROW(TQueue<int> q(-5));
}

TEST(TQueue, copied_queue_has_its_own_memory)
{
    TQueue<int> q1(4);
    q1.Push(10);
    q1.Push(20);

    TQueue<int> q2(q1);
    EXPECT_EQ(q1.GetSize(), q2.GetSize());
    EXPECT_EQ(q1.GetMaxSize(), q2.GetMaxSize());

    q2.Push(30);
    q2.Pop();

    EXPECT_EQ(2, q1.GetSize());
    EXPECT_EQ(10, q1.Top());
    EXPECT_EQ(2, q2.GetSize());
    EXPECT_EQ(20, q2.Top());
}

TEST(TQueue, can_assign_queues)
{
    TQueue<int> q1(3);
    q1.Push(100);
    q1.Push(200);

    TQueue<int> q2(7);
    q2.Push(999);
    q2 = q1;

    EXPECT_EQ(3, q2.GetMaxSize());
    EXPECT_EQ(2, q2.GetSize());
    EXPECT_EQ(100, q2.Pop());
    EXPECT_EQ(200, q2.Pop());
}

TEST(TQueue, can_self_assign_queue)
{
    TQueue<int> q(3);
    q.Push(7);
    q.Push(8);

    ASSERT_NO_THROW(q = q);
    EXPECT_EQ(2, q.GetSize());
    EXPECT_EQ(7, q.Pop());
    EXPECT_EQ(8, q.Pop());
}

TEST(TQueue, is_empty_works_correctly)
{
    TQueue<int> q(2);
    EXPECT_TRUE(q.IsEmpty());

    q.Push(1);
    EXPECT_FALSE(q.IsEmpty());

    q.Pop();
    EXPECT_TRUE(q.IsEmpty());
}

TEST(TQueue, is_full_works_correctly)
{
    TQueue<int> q(2);
    EXPECT_FALSE(q.IsFull());

    q.Push(1);
    EXPECT_FALSE(q.IsFull());

    q.Push(2);
    EXPECT_TRUE(q.IsFull());

    q.Pop();
    EXPECT_FALSE(q.IsFull());
}

TEST(TQueue, get_size_tracks_element_count)
{
    TQueue<int> q(5);
    EXPECT_EQ(0, q.GetSize());

    q.Push(1);
    q.Push(2);
    q.Push(3);
    EXPECT_EQ(3, q.GetSize());

    q.Pop();
    EXPECT_EQ(2, q.GetSize());
}

TEST(TQueue, get_max_size_returns_capacity)
{
    TQueue<int> q(17);
    EXPECT_EQ(17, q.GetMaxSize());
}

TEST(TQueue, push_adds_elements_and_throws_on_overflow)
{
    TQueue<int> q(2);
    ASSERT_NO_THROW(q.Push(11));
    ASSERT_NO_THROW(q.Push(22));
    ASSERT_ANY_THROW(q.Push(33));
}

TEST(TQueue, pop_returns_elements_in_fifo_order_and_wraps_around)
{
    TQueue<int> q(3);
    q.Push(1);
    q.Push(2);
    q.Push(3);

    EXPECT_EQ(1, q.Pop());
    EXPECT_EQ(2, q.Pop());

    q.Push(4);
    q.Push(5);

    EXPECT_EQ(3, q.Pop());
    EXPECT_EQ(4, q.Pop());
    EXPECT_EQ(5, q.Pop());
}

TEST(TQueue, pop_throws_when_queue_is_empty)
{
    TQueue<int> q(3);
    ASSERT_ANY_THROW(q.Pop());
}

TEST(TQueue, top_peeks_front_without_removing_and_throws_when_empty)
{
    TQueue<int> q(3);
    ASSERT_ANY_THROW(q.Top());

    q.Push(42);
    q.Push(99);

    EXPECT_EQ(42, q.Top());
    EXPECT_EQ(42, q.Top());
    EXPECT_EQ(2, q.GetSize());
}

TEST(TCluster, can_create_cluster_with_valid_parameters)
{
    ASSERT_NO_THROW(TCluster(100, 16, 10, 0.5, 1));
    TCluster cluster(100, 16, 10, 0.5, 1);
    EXPECT_EQ(16, cluster.GetFreeNodes());
    EXPECT_EQ(0, cluster.GetQueueCount());
}

TEST(TCluster, throws_on_invalid_parameters)
{
    ASSERT_ANY_THROW(TCluster(9, 10, 10, 0.5));
    ASSERT_ANY_THROW(TCluster(1001, 10, 10, 0.5));
    ASSERT_ANY_THROW(TCluster(100, 0, 10, 0.5));
    ASSERT_ANY_THROW(TCluster(100, 65, 10, 0.5));
    ASSERT_ANY_THROW(TCluster(100, 10, 4, 0.5));
    ASSERT_ANY_THROW(TCluster(100, 10, 51, 0.5));
    ASSERT_ANY_THROW(TCluster(100, 10, 10, -0.1));
    ASSERT_ANY_THROW(TCluster(100, 10, 10, 1.0));
}

TEST(TCluster, get_free_nodes_reflects_available_nodes)
{
    TCluster cluster(20, 8, 10, 0.0, 42);
    EXPECT_EQ(8, cluster.GetFreeNodes());

    cluster.Step();
    EXPECT_LT(cluster.GetFreeNodes(), 8);
    EXPECT_GE(cluster.GetFreeNodes(), 0);
}

TEST(TCluster, get_queue_count_increases_when_cluster_is_busy)
{
    TCluster cluster(30, 1, 10, 0.0, 42);
    for (int i = 0; i < 15; i++)
    {
        cluster.Step();
    }
    EXPECT_GT(cluster.GetQueueCount(), 0);
    EXPECT_LE(cluster.GetQueueCount(), 10);
}

TEST(TCluster, step_executes_single_tick_correctly)
{
    TCluster cluster(10, 4, 5, 0.999999999, 10);

    cluster.Step();
    cluster.Step();
    cluster.Step();

    TClusterStats st = cluster.GetStats();
    EXPECT_EQ(0, st.generatedTasks);
    EXPECT_EQ(3, st.idleTicks);
    EXPECT_EQ(4, cluster.GetFreeNodes());
}

TEST(TCluster, run_simulates_all_ticks_with_zero_tasks)
{
    TCluster cluster(50, 8, 10, 0.999999999, 42);
    cluster.Run();
    TClusterStats st = cluster.GetStats();

    EXPECT_EQ(0, st.generatedTasks);
    EXPECT_EQ(0, st.rejectedTasks);
    EXPECT_EQ(0, st.completedTasks);
    EXPECT_EQ(0, st.uncompletedTasks);
    EXPECT_EQ(0, st.queuedTasks);
    EXPECT_EQ(50, st.idleTicks);
    EXPECT_DOUBLE_EQ(0.0, st.avgLoad);
}

TEST(TCluster, run_generates_task_every_tick_when_alpha_is_zero)
{
    TCluster cluster(100, 16, 20, 0.0, 42);
    cluster.Run();
    TClusterStats st = cluster.GetStats();

    EXPECT_EQ(100, st.generatedTasks);
}

TEST(TCluster, rejects_tasks_when_queue_overflows)
{
    TCluster cluster(200, 1, 5, 0.0, 77);
    cluster.Run();
    TClusterStats st = cluster.GetStats();

    EXPECT_GT(st.rejectedTasks, 0);
}

TEST(TCluster, tasks_complete_and_release_nodes_over_time)
{
    TCluster cluster(100, 32, 20, 0.3, 55);
    cluster.Run();
    TClusterStats st = cluster.GetStats();

    EXPECT_GT(st.completedTasks, 0);
}

TEST(TCluster, get_stats_returns_valid_average_load)
{
    TCluster cluster(300, 32, 25, 0.4, 99);
    cluster.Run();
    TClusterStats st = cluster.GetStats();

    EXPECT_GE(st.avgLoad, 0.0);
    EXPECT_LE(st.avgLoad, 100.0);
}

TEST(TCluster, get_stats_preserves_total_task_balance)
{
    TCluster cluster(500, 16, 10, 0.2, 123);
    cluster.Run();
    TClusterStats st = cluster.GetStats();

    int totalAccounted = st.rejectedTasks + st.completedTasks + st.uncompletedTasks + st.queuedTasks;
    EXPECT_EQ(st.generatedTasks, totalAccounted);
}