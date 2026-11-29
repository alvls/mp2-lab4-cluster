#include "cluster.h"
#include <stdexcept>

using namespace std;

TCluster::TCluster(int _T, int _P, int _Q, double _alpha, unsigned int seed)
    : totalTicks(_T), totalNodes(_P), queueSize(_Q), alpha(_alpha),
      freeNodes(_P), taskQueue(_Q), totalBusyNodesTicks(0), gen(seed)
{
    if (_T < 10 || _T > 1000)
        throw invalid_argument("Время T должно быть от 10 до 1000 тактов");
    if (_P < 1 || _P > 64)
        throw invalid_argument("Количество узлов P должно быть от 1 до 64");
    if (_Q < 5 || _Q > 50)
        throw invalid_argument("Размер очереди Q должен быть от 5 до 50");
    if (_alpha < 0.0 || _alpha >= 1.0)
        throw invalid_argument("Порог alpha должен быть в диапазоне [0, 1)");
}

void TCluster::Step()
{

    for (size_t i = 0; i < activeTasks.size(); )
    {
        activeTasks[i].ticksLeft--;
        if (activeTasks[i].ticksLeft <= 0)
        {
            freeNodes += activeTasks[i].nodes;
            stats.completedTasks++;
            activeTasks[i] = activeTasks.back();
            activeTasks.pop_back();
        }
        else
        {
            i++;
        }
    }

  
    uniform_real_distribution<double> probDist(0.0, 1.0);
    double rn = probDist(gen);

    if (rn > alpha) 
    {
        stats.generatedTasks++;

        uniform_int_distribution<int> nodesDist(1, totalNodes);
        uniform_int_distribution<int> ticksDist(1, 10);
        TTask newTask(nodesDist(gen), ticksDist(gen));

        if (taskQueue.IsFull())
        {
            stats.rejectedTasks++;
        }
        else
        {
            taskQueue.Push(newTask);
        }
    }


    while (!taskQueue.IsEmpty() && taskQueue.Top().nodes <= freeNodes)
    {
        TTask nextTask = taskQueue.Pop();
        freeNodes -= nextTask.nodes;
        activeTasks.push_back(nextTask);
    }


    int busyNodes = totalNodes - freeNodes;
    if (busyNodes == 0)
    {
        stats.idleTicks++;
    }
    totalBusyNodesTicks += busyNodes;
}

void TCluster::Run()
{
    for (int t = 0; t < totalTicks; t++)
    {
        Step();
    }
}

TClusterStats TCluster::GetStats() const
{
    TClusterStats res = stats;
    res.uncompletedTasks = static_cast<int>(activeTasks.size());
    res.queuedTasks = taskQueue.GetSize();
    res.avgLoad = (static_cast<double>(totalBusyNodesTicks) / (totalTicks * totalNodes)) * 100.0;
    return res;
}