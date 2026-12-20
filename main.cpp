#include "base/cluster.h"
#include <iostream>
#include <random>
#include <iomanip>
#include <limits>
#include <string>
#include <clocale>

using namespace std;

const int MIN_TASK_TIME = 1;
const int MAX_TASK_TIME = 10;

int readInt(const string& prompt, int minValue, int maxValue)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value && value >= minValue && value <= maxValue)
            return value;

        cout << "Ошибка: введите целое число от "
             << minValue << " до " << maxValue << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readThreshold()
{
    double value;

    while (true)
    {
        cout << "Порог генерации задач tr (от 0 до 1): ";

        if (cin >> value && value >= 0.0 && value <= 1.0)
            return value;

        cout << "Ошибка: введите число от 0 до 1.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main()
{
    setlocale(LC_ALL, "");

    cout << "=== Имитация системы управления кластером ===\n\n";

    const int T = readInt("Количество тактов T (10..1000): ", 10, 1000);
    const int P = readInt("Количество процессоров P (1..64): ", 1, MaxProcessorCount);
    const int Q = readInt("Максимальный размер очереди Q (5..50): ", 5, MaxQueueSize);
    const double tr = readThreshold();

    random_device rd;
    mt19937 generator(rd());

    uniform_real_distribution<double> probability(0.0, 1.0);
    uniform_int_distribution<int> taskTime(MIN_TASK_TIME, MAX_TASK_TIME);

    TCluster cluster(P, Q);

    cout << "\nПараметры моделирования:\n";
    cout << "Тактов: " << T
         << ", процессоров: " << P
         << ", размер очереди: " << Q
         << ", порог tr: " << tr << "\n";

    cout << "\nДлительность одной задачи в модели: "
         << MIN_TASK_TIME << ".." << MAX_TASK_TIME
         << " тактов (это допущение, так как на доске диапазон не указан).\n\n";

    cout << "Статистика по тактам:\n";
    cout << "Такт | Создано | Отказы | Готово | Невыполнено | В очереди | Простой кластера\n";
    cout << string(82, '-') << '\n';

    for (int tick = 1; tick <= T; ++tick)
    {
        const int duration = probability(generator) > tr ? taskTime(generator) : 0;
        cluster.Tick(duration);

        cout << tick << " | "
             << cluster.GetGeneratedTasks() << " | "
             << cluster.GetRejectedTasks() << " | "
             << cluster.GetCompletedTasks() << " | "
             << cluster.GetUnfinishedTasks() << " | "
             << cluster.GetQueueSize() << " | "
             << (cluster.GetBusyProcessors() == 0 ? "да" : "нет")
             << '\n';
    }

    cout << "\n=== Итоговая статистика ===\n";
    cout << "1. Появившиеся (сгенерированные) задачи: " << cluster.GetGeneratedTasks() << '\n';
    cout << "2. Отказы: " << cluster.GetRejectedTasks() << '\n';
    cout << "3. Выполненные задачи: " << cluster.GetCompletedTasks() << '\n';
    cout << "4. Невыполненные задачи: " << cluster.GetUnfinishedTasks() << '\n';
    cout << "5. Остаток задач в очереди: " << cluster.GetQueueSize() << '\n';
    cout << "6. Такты простоя кластера: " << cluster.GetClusterIdleTicks() << '\n';
    cout << "7. Средняя загрузка кластера: " << fixed << setprecision(2)
         << cluster.GetAverageLoad() << "%\n";

    cout << "\nДополнительная информация:\n";
    cout << "Задач ещё выполняется на процессорах: " << cluster.GetBusyProcessors() << '\n';
    cout << "Суммарный простой процессоров: "
         << cluster.GetProcessorIdleTicks() << " процессоро-тактов\n";

    return 0;
}
