#include <iostream>
#include <iomanip>
#include "cluster.h"

using namespace std;

int main()
{
    #ifdef _WIN32
        setlocale(LC_ALL, "Russian");
    #endif
    int T, P, Q;
    double alpha;

    cout << "=== Имитация системы управления кластером ===" << endl;
    cout << "Введите время моделирования T (10..1000 тактов): ";
    cin >> T;
    cout << "Введите количество узлов кластера P (1..64): ";
    cin >> P;
    cout << "Введите размер очереди Q (5..50): ";
    cin >> Q;
    cout << "Введите порог появления задачи alpha [0..1): ";
    cin >> alpha;

    try
    {
        TCluster cluster(T, P, Q, alpha);
        cluster.Run();

        TClusterStats st = cluster.GetStats();

        cout << "\n=== Результаты моделирования на такте " << T << " ===" << endl;
        cout << "1. Появилось заданий (программ): " << st.generatedTasks << endl;
        cout << "2. Отказы (очередь заполнена):   " << st.rejectedTasks << endl;
        cout << "3. Выполнено:                    " << st.completedTasks << endl;
        cout << "4. Не выполнено (на узлах):      " << st.uncompletedTasks << endl;
        cout << "5. Осталось в очереди:           " << st.queuedTasks << endl;
        cout << "6. Тактов простоя кластера:      " << st.idleTicks << endl;
        cout << fixed << setprecision(2);
        cout << "7. Средняя загрузка кластера:    " << st.avgLoad << "%" << endl;
    }
    catch (const exception& e)
    {
        cout << "Ошибка параметров: " << e.what() << endl;
    }

    return 0;
}