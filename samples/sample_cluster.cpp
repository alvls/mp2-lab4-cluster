#include <iostream>
#include "cluster.h"

int main() {
    setlocale(LC_ALL, "Russian");

    SimulationParams params;
    std::cout << "=== Имитация системы управления кластером ===\n";
    std::cout << "Введите время моделирования T (10..1000): ";
    std::cin >> params.T;

    std::cout << "Введите количество процессоров P (1..64): ";
    std::cin >> params.P;

    std::cout << "Введите размер очереди Q (5..50): ";
    std::cin >> params.Q;

    std::cout << "Введите порог генерации задачи tr (0..1): ";
    std::cin >> params.tr;

    try {
        TCluster cluster(params);
        SimulationStats res = cluster.Run();

        std::cout << "\n=== Результаты моделирования на такте T = " << params.T << " ===\n";
        std::cout << "1) Появилось заданий (программ): " << res.totalGenerated << "\n";
        std::cout << "2) Отказов:                      " << res.rejected << "\n";
        std::cout << "3) Выполнено:                    " << res.completed << "\n";
        std::cout << "4) Не выполнено:                 " << res.uncompleted << "\n";
        std::cout << "5) Осталось в очереди:           " << res.leftInQueue << "\n";
        std::cout << "6) Тактов простоя:               " << res.idleTicks << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка входных параметров: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
