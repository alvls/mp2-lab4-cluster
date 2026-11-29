#include "../sln/TClaster.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>

void TCluster::AddTask(int id, int time, int required_processors) {
    if (time <= 0)
        throw std::invalid_argument("Wrong execution time");
    if (required_processors <= 0 || required_processors > static_cast<int>(processors.size()))
        throw std::invalid_argument("Wrong required processors");
    total_tasks++;
    if (queue.is_full()) {
        rejected_tasks++;
        return;
    }
    TTask task;
    task.id = id;
    task.time = time;
    task.required_processors = required_processors;
    queue.Push(task);
    tasks_in_queue++;
}

int TCluster::CountFreeProcessors() const {
    int count = 0;
    for (const TProcessor& p : processors) {
        if (p.remaining_time == 0) count++;
    }
    return count;
}

void TCluster::GenerateTask() {
    double chance = rand() / (RAND_MAX + 1.0);
    if (chance < probability) {
        int time = rand() % 10 + 1;
        int required = rand() % static_cast<int>(processors.size()) + 1;
        AddTask(next_id, time, required);
        next_id++;
    }
}

void TCluster::DistributeTasks() {
    while (!queue.is_empty()) {
        TTask task = queue.Peek();
        if (task.required_processors > CountFreeProcessors()) break;
        queue.Pop();
        tasks_in_queue--;
        int count = 0;
        for (TProcessor& p : processors) {
            if (p.remaining_time == 0) {
                p.remaining_time = task.time;
                p.task_id = task.id;
                count++;
                if (count == task.required_processors) break;
            }
        }
    }
}

void TCluster::Simulate(int ticks) {
    if (ticks < 10 || ticks > 1000)
        throw std::invalid_argument("Wrong number of ticks");
    for (int i = 0; i < ticks; i++) {
        total_ticks++;
        GenerateTask();
        DistributeTasks();
        int busy = static_cast<int>(processors.size()) - CountFreeProcessors();
        busy_processor_ticks += busy;
        if (busy == 0) idle_ticks++;
        std::vector<int> finished;
        for (TProcessor& p : processors) {
            if (p.remaining_time > 0) {
                p.remaining_time--;
                if (p.remaining_time == 0) {
                    if (std::find(finished.begin(), finished.end(), p.task_id) == finished.end()) {
                        finished.push_back(p.task_id);
                        completed_tasks++;
                    }
                    p.task_id = -1;
                }
            }
        }
    }
}

void TCluster::PrintStats() const {
    std::cout << "Всего заданий: " << total_tasks << "\n";
    std::cout << "Отказов: " << rejected_tasks << "\n";
    std::cout << "Выполнено: " << completed_tasks << "\n";
    std::cout << "Не выполнено: " << total_tasks - completed_tasks << "\n";
    std::cout << "Остаток в очереди: " << tasks_in_queue << "\n";
    std::cout << "Тактов простоя: " << idle_ticks << "\n";
    std::cout << "Средняя загрузка: " << GetAverageLoad() << "%\n";
}

void TCluster::SetProbability(double p) {
    if (p < 0 || p > 1) throw std::invalid_argument("Wrong probability");
    probability = p;
}
int TCluster::GetTotalTasks() const { return total_tasks; }
int TCluster::GetCompletedTasks() const { return completed_tasks; }
int TCluster::GetRejectedTasks() const { return rejected_tasks; }
int TCluster::GetTasksInQueue() const { return tasks_in_queue; }
int TCluster::GetIdleTicks() const { return idle_ticks; }
double TCluster::GetAverageLoad() const {
    if (total_ticks == 0) return 0;
    double load = static_cast<double>(busy_processor_ticks) / total_ticks / processors.size();
    return load * 100;
}
