#include "cluster.h"
#include "generator.h"

#include <algorithm>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

template <class T, class Check>
T readValue(const char* prompt, T initial, Check valid)
{
  for (;;)
  {
    std::cout << prompt << " [" << initial << "]: ";
    std::string line;
    if (!std::getline(std::cin, line))
      throw std::runtime_error("Ввод прерван.");
    if (line.empty())
      return initial;

    std::replace(line.begin(), line.end(), ',', '.');
    std::istringstream input(line);
    T value;
    char extra;
    if ((input >> value) && !(input >> extra) && valid(value))
      return value;
    std::cout << "Проверь значение и введи его ещё раз.\n";
  }
}

void printTick(int number, const TickResult& step, int nodes)
{
  std::cout << "Такт " << std::setw(4) << number << "  ["
            << std::string(step.busyNodes, '#') << std::string(nodes - step.busyNodes, '.') << "] "
            << step.busyNodes << '/' << nodes << " процессоров"
            << "  появилось " << step.arrived << "  отказов " << step.refused
            << "  запущено " << step.started
            << "  завершено " << step.finished << "  в очереди " << step.waiting << '\n';
}

unsigned int readSeed(int argc, char* argv[])
{
  if (argc == 1)
    return std::random_device{}();
  if (argc == 2)
  {
    std::istringstream input(argv[1]);
    long long seed;
    char extra;
    if ((input >> seed) && !(input >> extra) && seed >= 0
        && seed <= std::numeric_limits<unsigned int>::max())
      return static_cast<unsigned int>(seed);
  }
  throw std::invalid_argument("Укажи одно целое начальное число генератора от 0 до 4294967295.");
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
#endif
  try
  {
    unsigned int seed = readSeed(argc, argv);
    std::cout << "Имитация работы кластера\n"
              << "Enter выбирает значение в квадратных скобках.\n\n";
    int ticks = readValue("Число тактов T (10..1000)", 10,
      [](int value) { return value >= 10 && value <= 1000; });
    int nodes = readValue("Число процессоров P (1..64)", 16,
      [](int value) { return value >= 1 && value <= 64; });
    int queueSize = readValue("Размер очереди Q (5..50)", 10,
      [](int value) { return value >= 5 && value <= 50; });
    double threshold = readValue("Порог появления задачи Tr (0..1)", 0.5,
      [](double value) { return value >= 0.0 && value <= 1.0; });

    Cluster cluster(nodes, queueSize);
    TaskGenerator generator(nodes, threshold, 1, ticks, seed);
    std::cout << '\n';
    for (int i = 1; i <= ticks; ++i)
    {
      TickResult step = cluster.tick([&generator] { return generator.next(); });
      printTick(i, step, nodes);
    }

    ClusterStats stats = cluster.stats();
    std::cout << "\nИтоги\n"
              << "Тактов: " << stats.ticks << '\n'
              << "Появилось задач: " << stats.total << '\n'
              << "Отказов: " << stats.refused << '\n'
              << "Выполнено: " << stats.completed << '\n'
              << "Не выполнено (в работе): " << stats.running << '\n'
              << "Осталось в очереди: " << stats.waiting << '\n'
              << "Тактов простоя: " << stats.idleTicks << '\n'
              << "Средняя загрузка: " << std::fixed << std::setprecision(2)
              << stats.load << "%\n";
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
