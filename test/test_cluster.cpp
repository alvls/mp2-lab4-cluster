#include "gtest.h"
#include "cluster.h"

TEST(TCluster, validates_input_parameters) {
    EXPECT_ANY_THROW(TCluster({ 5, 4, 10, 0.5 }));
    EXPECT_ANY_THROW(TCluster({ 1001, 4, 10, 0.5 }));
    EXPECT_ANY_THROW(TCluster({ 10, 0, 10, 0.5 }));
    EXPECT_ANY_THROW(TCluster({ 10, 65, 10, 0.5 }));
    EXPECT_ANY_THROW(TCluster({ 10, 4, 4, 0.5 }));
    EXPECT_ANY_THROW(TCluster({ 10, 4, 51, 0.5 }));
    EXPECT_ANY_THROW(TCluster({ 10, 4, 10, -0.1 }));
    EXPECT_ANY_THROW(TCluster({ 10, 4, 10, 1.1 }));
}

TEST(TCluster, conservation_of_tasks_holds) {
    SimulationParams params{ 200, 16, 15, 0.4 };
    TCluster cluster(params, 42);
    SimulationStats s = cluster.Run();

    EXPECT_EQ(s.totalGenerated, s.rejected + s.completed + s.uncompleted + s.leftInQueue);
}

TEST(TCluster, threshold_one_generates_no_tasks_and_full_idle) {
    SimulationParams params{ 50, 8, 10, 1.0 };
    TCluster cluster(params, 42);
    SimulationStats s = cluster.Run();

    EXPECT_EQ(0, s.totalGenerated);
    EXPECT_EQ(50, s.idleTicks);
}

TEST(TCluster, manual_steps_handle_queue_overflow_and_execution) {
    SimulationParams params{ 10, 4, 5, 0.5 };
    TCluster cluster(params, 1);

    cluster.StepManual(true, TTask(1, 4, 3));
    EXPECT_EQ(0, cluster.GetFreeProcessors());
    EXPECT_EQ(0, cluster.GetQueueCount());

    for (int i = 0; i < 6; ++i) {
        cluster.SubmitManualTask(TTask(i + 2, 2, 2));
    }
    EXPECT_EQ(5, cluster.GetQueueCount());
    EXPECT_EQ(1, cluster.GetStats().rejected);
}
