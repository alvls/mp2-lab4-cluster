#include "tcluster.h"
#include <iostream>
#include <locale>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "Russian");
    while (true) {
        int nodes, q_size, ticks;
        double prob;

        std::cout << "Введите количество серверов (1-64): ";
        std::cin >> nodes;
        std::cout << "Введите размер очереди (5-50): ";
        std::cin >> q_size;
        std::cout << "Введите количество тактов (1-1000): ";
        std::cin >> ticks;
        std::cout << "Введите вероятность появления задачи (0-1): ";
        std::cin >> prob;

        try {
            TCluster cluster(nodes, q_size);
            cluster.SetProbability(prob);
            cluster.Simulate(ticks);
            cluster.PrintStats();
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }

        std::cout << "\nПродолжить? (1 - да, 0 - нет): ";
        int choice;
        std::cin >> choice;
        if (choice == 0) break;
    }
    return 0;
}