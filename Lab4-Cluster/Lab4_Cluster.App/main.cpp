#include "simulator.h"
#include <iostream>
#include <string>
#include <vector>

int main() {
    cluster::SimConfig config;
    config.numNodes = 3;
    config.cpuPerNode = 100;
    config.ramPerNode = 1024;
    config.horizon = 100.0;
    config.arrivalRate = 0.5;

    std::vector<std::string> schedulers = {
        "FirstFit",
        "BestFit",
        "WorstFit",
        "RoundRobin"
    };

    std::cout << "=== Starting Cluster Simulation ===\n";

    for (const auto& schedName : schedulers) {
        config.schedulerName = schedName;

        std::cout << "\n----------------------------------------\n";
        std::cout << "Running Scheduler: " << schedName << "\n";

        cluster::Simulator sim(config);
        sim.run();
        sim.printMetrics();
    }

    std::cout << "\nAll simulations completed successfully!\n";
    return 0;
}