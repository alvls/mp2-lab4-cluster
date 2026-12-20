#include "tcluster.h"
#include <iostream>
#include <stdexcept>
#include <set>

TCluster::TCluster(int nodes_count, int queue_size) : task_queue(queue_size) {
    if (nodes_count < 1 || nodes_count > 64)
        throw std::invalid_argument("Nodes count out of range (1-64)");
    if (queue_size < MIN_Q || queue_size > MAX_Q)
        throw std::invalid_argument("Queue size out of range (5-50)");
    
    nodes.resize(nodes_count);
    rng.seed(std::random_device{}());
}

void TCluster::SetProbability(double p) {
    if (p < 0.0 || p > 1.0)
        throw std::invalid_argument("Probability must be in [0, 1]");
    p_generate = p;
}

void TCluster::AddTask(int id, int duration) {
    if (duration <= 0)
        throw std::invalid_argument("Task duration must be positive");
    stats.total++;
    
    if (task_queue.isFull()) {
        stats.dropped++;
        return;
    }
    task_queue.Push({id, duration});
    stats.in_queue++;
}

int TCluster::CountFreeNodes() const {
    int free = 0;
    for (const auto& n : nodes) {
        if (!n.occupied) free++;
    }
    return free;
}

void TCluster::GenerateNewTask() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    if (dist(rng) < p_generate) {
        std::uniform_int_distribution<int> dur_dist(1, 10);
        AddTask(next_id++, dur_dist(rng));
    }
}

void TCluster::ProcessRunning() {
    std::set<int> finished_tasks;
    for (auto& n : nodes) {
        if (n.occupied && n.remaining > 0) {
            n.remaining--;
            if (n.remaining == 0) {
                n.occupied = false;
                finished_tasks.insert(n.task_id);
                n.task_id = -1;
            }
        }
    }
    stats.finished += (int)finished_tasks.size();
}

void TCluster::ProcessQueue() {
    while (!task_queue.isEmpty() && CountFreeNodes() > 0) {
        TTask t = task_queue.Pop();
        stats.in_queue--;
        
        for (auto& n : nodes) {
            if (!n.occupied) {
                n.occupied = true;
                n.task_id = t.id;
                n.remaining = t.duration;
                break;
            }
        }
    }
}

void TCluster::UpdateStats() {
    int busy = (int)nodes.size() - CountFreeNodes();
    stats.busy_ticks += busy;
    if (busy == 0) stats.idle_ticks++;
}

void TCluster::Simulate(int ticks) {
    if (ticks < 1 || ticks > 1000)
        throw std::invalid_argument("Ticks must be in [1, 1000]");
    total_time = ticks;

    for (int i = 1; i <= ticks; ++i) {
        ProcessRunning();
        GenerateNewTask();
        ProcessQueue();
        UpdateStats();
    }
}

void TCluster::PrintStats() const {
    int on_nodes = 0;
    for (const auto& n : nodes) {
        if (n.occupied) on_nodes++;
    }

    std::cout << "\n=== РЕЗУЛЬТАТЫ СИМУЛЯЦИИ ===\n";
    std::cout << "Сгенерировано задач:    " << stats.total << "\n";
    std::cout << "Отклонено (очередь):    " << stats.dropped << "\n";
    std::cout << "Выполнено:              " << stats.finished << "\n";
    std::cout << "В процессе:             " << on_nodes << "\n";
    std::cout << "Ожидает в очереди:      " << stats.in_queue << "\n";
    std::cout << "Тактов простоя:         " << stats.idle_ticks << "\n";
    std::cout << "Средняя загрузка:       " << GetAverageLoad() << "%\n";
}

double TCluster::GetAverageLoad() const {
    if (total_time == 0) return 0.0;
    return 100.0 * stats.busy_ticks / (total_time * (double)nodes.size());
}

int TCluster::GetTotalTasks() const { return stats.total; }
int TCluster::GetCompletedTasks() const { return stats.finished; }
int TCluster::GetRejectedTasks() const { return stats.dropped; }
int TCluster::GetTasksInQueue() const { return stats.in_queue; }
int TCluster::GetIdleTicks() const { return stats.idle_ticks; }