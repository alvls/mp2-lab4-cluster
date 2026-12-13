#include <iostream>
#include <queue>
#include <vector>
#include <random>
#include <iomanip>
#include <limits>
#include <string>
#include <clocale>

using namespace std;

// Максимальная длительность выполнения одной задачи.
// На доске диапазон длительности задачи не указан,
// поэтому в этой модели он принят равным 1..10 тактов.
const int MIN_TASK_TIME = 1;
const int MAX_TASK_TIME = 10;

// Проверка и ввод целого параметра в заданном диапазоне.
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

// Проверка и ввод порога генерации задач.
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

    // Входные параметры с доски.
    const int T = readInt("Количество тактов T (10..1000): ", 10, 1000);
    const int P = readInt("Количество процессоров P (1..64): ", 1, 64);
    const int Q = readInt("Максимальный размер очереди Q (5..50): ", 5, 50);
    const double tr = readThreshold();

    // Генератор случайных чисел.
    random_device rd;
    mt19937 generator(rd());

    uniform_real_distribution<double> probability(0.0, 1.0);
    uniform_int_distribution<int> taskTime(MIN_TASK_TIME, MAX_TASK_TIME);

    // Очередь хранит длительность выполнения ожидающих задач.
    queue<int> waitingQueue;

    // 0 означает, что процессор свободен.
    // Положительное число — сколько тактов осталось задаче.
    vector<int> processors(P, 0);

    // Статистика.
    int generatedTasks = 0;
    int rejectedTasks = 0;
    int completedTasks = 0;
    int clusterIdleTicks = 0;
    long long processorIdleTicks = 0;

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

    // Основной цикл моделирования.
    for (int tick = 1; tick <= T; ++tick)
    {
        // 1. Проверка выполняющихся процессов.
        // Уменьшаем оставшееся время каждой выполняющейся задачи.
        // Если время стало равно нулю, задача завершена.
        for (int i = 0; i < P; ++i)
        {
            if (processors[i] > 0)
            {
                --processors[i];

                if (processors[i] == 0)
                    ++completedTasks;
            }
        }

        // 2. Генерация новой задачи и добавление её в очередь.
        // По условию с доски новая задача появляется, если r_n > tr,
        // где r_n — случайное число от 0 до 1.
        const double randomValue = probability(generator);

        if (randomValue > tr)
        {
            ++generatedTasks;

            const int duration = taskTime(generator);

            if (static_cast<int>(waitingQueue.size()) < Q)
            {
                waitingQueue.push(duration);
            }
            else
            {
                // Очередь заполнена — задача получает отказ.
                ++rejectedTasks;
            }
        }

        // 3. Обработка очереди.
        // Свободные процессоры получают задачи из начала очереди.
        for (int i = 0; i < P; ++i)
        {
            if (processors[i] == 0 && !waitingQueue.empty())
            {
                processors[i] = waitingQueue.front();
                waitingQueue.pop();
            }
        }

        // 4. Накопление статистики.
        int busyProcessors = 0;

        for (int i = 0; i < P; ++i)
        {
            if (processors[i] > 0)
                ++busyProcessors;
        }

        const int freeProcessors = P - busyProcessors;

        // Такт простоя кластера — такт, в течение которого
        // не занят ни один процессор.
        if (busyProcessors == 0)
            ++clusterIdleTicks;

        // Дополнительный показатель: суммарный простой всех процессоров
        // в процессоро-тактах.
        processorIdleTicks += freeProcessors;

        // Невыполненные задачи включают задачи в очереди
        // и задачи, которые ещё выполняются на процессорах.
        const int unfinishedTasks =
            static_cast<int>(waitingQueue.size()) + busyProcessors;

        // 5. Вывод статистики на каждом такте.
        cout << tick << " | "
             << generatedTasks << " | "
             << rejectedTasks << " | "
             << completedTasks << " | "
             << unfinishedTasks << " | "
             << waitingQueue.size() << " | "
             << (busyProcessors == 0 ? "да" : "нет")
             << '\n';
    }

    // Итоговая статистика после T тактов.
    int runningTasks = 0;

    for (int i = 0; i < P; ++i)
    {
        if (processors[i] > 0)
            ++runningTasks;
    }

    const int tasksInQueue = static_cast<int>(waitingQueue.size());
    const int unfinishedTasks = tasksInQueue + runningTasks;

    cout << "\n=== Итоговая статистика ===\n";
    cout << "1. Появившиеся (сгенерированные) задачи: " << generatedTasks << '\n';
    cout << "2. Отказы: " << rejectedTasks << '\n';
    cout << "3. Выполненные задачи: " << completedTasks << '\n';
    cout << "4. Невыполненные задачи: " << unfinishedTasks << '\n';
    cout << "5. Остаток задач в очереди: " << tasksInQueue << '\n';
    cout << "6. Такты простоя кластера: " << clusterIdleTicks << '\n';

    cout << "\nДополнительная информация:\n";
    cout << "Задач ещё выполняется на процессорах: " << runningTasks << '\n';
    cout << "Суммарный простой процессоров: "
         << processorIdleTicks << " процессоро-тактов\n";

    return 0;
}
