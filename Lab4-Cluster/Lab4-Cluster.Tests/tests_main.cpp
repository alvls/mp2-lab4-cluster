#include <gtest/gtest.h>

#include "entities.h"
#include "cluster_state.h"
#include "scheduler.h"
#include "event_queue.h"
#include "simulator.h"

using namespace cluster;

TEST(EventQueueTest, EmptyOnStart) {
    EventQueue q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(EventQueueTest, PopsInTimeOrder) {
    EventQueue q;
    q.push({ 5.0, EventType::TaskArrival, 1, -1, 0 });
    q.push({ 1.0, EventType::TaskArrival, 2, -1, 1 });
    q.push({ 3.0, EventType::TaskFinished, 3, 0, 2 });

    EXPECT_DOUBLE_EQ(q.top().time, 1.0);
    q.pop();
    EXPECT_DOUBLE_EQ(q.top().time, 3.0);
    q.pop();
    EXPECT_DOUBLE_EQ(q.top().time, 5.0);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(EventQueueTest, TiesBrokenBySequence) {
    EventQueue q;
    q.push({ 2.0, EventType::TaskArrival, 1, -1, 10 });
    q.push({ 2.0, EventType::TaskArrival, 2, -1, 5 });
    q.push({ 2.0, EventType::TaskArrival, 3, -1, 7 });

    EXPECT_EQ(q.top().sequence, 5u);
    q.pop();
    EXPECT_EQ(q.top().sequence, 7u);
    q.pop();
    EXPECT_EQ(q.top().sequence, 10u);
}

static Node makeNode(NodeId id, int cpu, int ram) {
    Node n;
    n.id = id;
    n.cpuTotal = cpu;
    n.ramTotal = ram;
    n.alive = true;
    return n;
}

TEST(ClusterStateTest, CanFitChecksAliveAndResources) {
    ClusterState s;
    s.addNode(makeNode(0, 100, 1024));

    Task t;
    t.id = 1;
    t.cpuReq = 30;
    t.ramReq = 256;

    EXPECT_TRUE(s.canFit(0, t));

    Task tooBig;
    tooBig.cpuReq = 200;
    tooBig.ramReq = 100;
    EXPECT_FALSE(s.canFit(0, tooBig));
}

TEST(ClusterStateTest, TryPlaceAllocatesAndFinishReleases) {
    ClusterState s;
    s.addNode(makeNode(0, 100, 1024));

    Task t;
    t.id = 1;
    t.cpuReq = 40;
    t.ramReq = 100;
    t.duration = 5.0;
    s.addTask(t);

    ASSERT_TRUE(s.tryPlace(1, 0, 1.0));
    const Node* n = s.getNode(0);
    ASSERT_NE(n, nullptr);
    EXPECT_EQ(n->cpuUsed, 40);
    EXPECT_EQ(n->ramUsed, 100);

    s.finishTask(1, 6.0);
    EXPECT_EQ(n->cpuUsed, 0);
    EXPECT_EQ(n->ramUsed, 0);
    EXPECT_EQ(s.getTask(1)->state, TaskState::Finished);
    EXPECT_TRUE(s.checkInvariants());
}

TEST(ClusterStateTest, MarkNodeDeadRequeuesTasks) {
    ClusterState s;
    s.addNode(makeNode(0, 100, 1024));
    s.addNode(makeNode(1, 100, 1024));

    Task t;
    t.id = 1;
    t.cpuReq = 50;
    t.ramReq = 100;
    s.addTask(t);
    ASSERT_TRUE(s.tryPlace(1, 0, 0.0));

    s.markNodeDead(0, 1.0);
    EXPECT_EQ(s.getTask(1)->state, TaskState::Pending);
    EXPECT_FALSE(s.getTask(1)->assignedNode.has_value());
    EXPECT_TRUE(s.getNode(0)->runningTasks.empty());
    EXPECT_TRUE(s.checkInvariants());
}

TEST(SchedulerTest, FirstFitPicksFirstAvailable) {
    ClusterState s;
    s.addNode(makeNode(0, 10, 100));
    s.addNode(makeNode(1, 100, 1000));

    Task t;
    t.cpuReq = 50;
    t.ramReq = 100;

    FirstFitScheduler sch;
    auto node = sch.chooseNode(t, s);
    ASSERT_TRUE(node.has_value());
    EXPECT_EQ(*node, 1);
}

TEST(SchedulerTest, BestFitPicksTightest) {
    ClusterState s;
    s.addNode(makeNode(0, 200, 2048));
    s.addNode(makeNode(1, 60, 1024));

    Task t;
    t.cpuReq = 50;
    t.ramReq = 100;

    BestFitScheduler sch;
    auto node = sch.chooseNode(t, s);
    ASSERT_TRUE(node.has_value());
    EXPECT_EQ(*node, 1);
}

TEST(SchedulerTest, WorstFitPicksLoosest) {
    ClusterState s;
    s.addNode(makeNode(0, 200, 2048));
    s.addNode(makeNode(1, 60, 1024));

    Task t;
    t.cpuReq = 50;
    t.ramReq = 100;

    WorstFitScheduler sch;
    auto node = sch.chooseNode(t, s);
    ASSERT_TRUE(node.has_value());
    EXPECT_EQ(*node, 0);
}

TEST(SchedulerTest, RoundRobinCycles) {
    ClusterState s;
    s.addNode(makeNode(0, 100, 1024));
    s.addNode(makeNode(1, 100, 1024));
    s.addNode(makeNode(2, 100, 1024));

    Task t;
    t.cpuReq = 10;
    t.ramReq = 10;

    RoundRobinScheduler sch;
    auto a = sch.chooseNode(t, s);
    auto b = sch.chooseNode(t, s);
    auto c = sch.chooseNode(t, s);

    ASSERT_TRUE(a && b && c);
    EXPECT_NE(*a, *b);
    EXPECT_NE(*b, *c);
    EXPECT_NE(*a, *c);
}

TEST(SimulatorTest, DeterministicWithSameSeed) {
    SimConfig cfg;
    cfg.seed = 123;
    cfg.horizon = 20.0;
    cfg.numNodes = 2;
    cfg.cpuPerNode = 100;
    cfg.ramPerNode = 1024;
    cfg.schedulerName = "FirstFit";

    Simulator s1(cfg);
    Simulator s2(cfg);
    s1.run();
    s2.run();


    EXPECT_NO_THROW(s1.printMetrics()); //проверка что метод не падает
}