#include "tcluster.h"
#include <iostream>
#include <stdexcept>
#include <set>

TCluster::TCluster(int server_count, int max_queue_size) : queue(max_queue_size) {
    if (server_count < 1 || server_count > 64)
        throw std::invalid_argument("Processors must be 1..64");
    if (max_queue_size < MIN_Q || max_queue_size > MAX_Q)
        throw std::invalid_argument("Queue must be 5..50");
    servers.resize(server_count);
}

void TCluster::SetProbability(double p) {
    if (p < 0.0 || p > 1.0)
        throw std::invalid_argument("tr must be 0..1");
    tr = p;
}

void TCluster::AddTask(int task_id, int execution_time) {
    if (execution_time <= 0)
        throw std::invalid_argument("Execution time must be positive");
    total_tasks++;
    TTask task{ task_id, execution_time };
    if (queue.is_full()) {
        rejected_tasks++;
        return;
    }
    queue.Push(task);
    tasks_in_queue++;
}

int TCluster::CountFreeServers() const {
    int free = 0;
    for (const auto& s : servers) if (!s.is_busy) free++;
    return free;
}

void TCluster::GenerateTask() {
    std::uniform_real_distribution<double> chance(0.0, 1.0);
    if (chance(generator) < tr) {
        std::uniform_int_distribution<int> time_dist(1, 10);
        int t = time_dist(generator);
        AddTask(next_task_id++, t);
    }
}

void TCluster::StepCheckRunning() {
    std::set<int> completed;
    for (auto& s : servers) {
        if (s.is_busy && s.remaining_time > 0) {
            s.remaining_time--;
            if (s.remaining_time == 0) {
                s.is_busy = false;
                completed.insert(s.current_task);
                s.current_task = -1;
            }
        }
    }
    completed_tasks += (int)completed.size();
}

void TCluster::StepGenerate() {
    GenerateTask();
}

void TCluster::StepQueue() {
    while (!queue.is_empty() && CountFreeServers() > 0) {
        TTask t = queue.Pop();
        tasks_in_queue--;
        for (auto& s : servers) {
            if (!s.is_busy) {
                s.is_busy = true;
                s.current_task = t.id;
                s.remaining_time = t.time;
                break;
            }
        }
    }
}

void TCluster::StepStats() {
    int busy = (int)servers.size() - CountFreeServers();
    busy_processor_ticks += busy;
    if (busy == 0) idle_ticks++;
}

void TCluster::PrintTickStats(int tick) const {
    std::cout << "Tick " << tick
              << " | tasks=" << total_tasks
              << " rejected=" << rejected_tasks
              << " completed=" << completed_tasks
              << " in_queue=" << tasks_in_queue
              << " idle=" << idle_ticks
              << " load=" << GetAverageLoad() << "%\n";
}

void TCluster::Simulate(int ticks) {
    if (ticks < 1 || ticks > 1000)
        throw std::invalid_argument("Ticks must be 1..1000");
    total_ticks = ticks;
    for (int i = 1; i <= ticks; ++i) {
        StepCheckRunning();
        StepGenerate();
        StepQueue();
        StepStats();
        PrintTickStats(i);
    }
}

void TCluster::PrintStats() const {
    int on_servers = 0;
    for (const auto& s : servers) if (s.is_busy) on_servers++;

    std::cout << "\n=== ИТОГОВАЯ СТАТИСТИКА ===\n";
    std::cout << "1. Появилось заданий:      " << total_tasks << "\n";
    std::cout << "2. Отказов:                 " << rejected_tasks << "\n";
    std::cout << "3. Выполнено:               " << completed_tasks << "\n";
    std::cout << "4. Осталось невыполнено:    "
              << (total_tasks - completed_tasks - rejected_tasks) << "\n";
    std::cout << "   (из них на серверах:     " << on_servers << ")\n";
    std::cout << "5. Осталось в очереди:      " << tasks_in_queue << "\n";
    std::cout << "6. Тактов простоя:          " << idle_ticks << "\n";
    std::cout << "7. Средняя загрузка:        " << GetAverageLoad() << "%\n";
}

double TCluster::GetAverageLoad() const {
    if (total_ticks == 0) return 0.0;
    return 100.0 * busy_processor_ticks / (total_ticks * (double)servers.size());
}

int TCluster::GetTotalTasks() const { return total_tasks; }
int TCluster::GetCompletedTasks() const { return completed_tasks; }
int TCluster::GetRejectedTasks() const { return rejected_tasks; }
int TCluster::GetTasksInQueue() const { return tasks_in_queue; }
int TCluster::GetIdleTicks() const { return idle_ticks; }
