#include "ClusterManager.h"
#include <iostream>

using namespace std;

int main()
{
  setlocale(LC_ALL, "Russian");
  int nodes;
  double L;
  int k;
  int ticks;
  cout << "¬ведите количество узлов в кластере (по умолчанию 16-64): ";
  cin >> nodes;
  cout << "¬ведите веро€тность по€влени€ задач (0 < L < 1): ";
  cin >> L;
  cout << "¬ведите максимальное количество задач на такт (k >= 1): ";
  cin >> k;
  cout << "¬ведите количество тактов работы системы: ";
  cin >> ticks;
  ClusterManager manager(nodes, L);
  for (int i = 0; i < ticks; ++i)
  {
    manager.generateTasks(k, L);
    manager.processTasks();
    manager.visualizeCluster();
  }
  manager.printStatistics();
  return 0;
}