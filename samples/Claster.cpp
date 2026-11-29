#include "../sln/TClaster.h"
#include <iostream>
#include <clocale>
#include <cstdlib>
#include <ctime>

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned int>(time(nullptr)));
    int choice = 1;
    do {
        int processors, queue_size, ticks;
        std::cout << "Введите количество процессоров (1-64): ";
        std::cin >> processors;
        std::cout << "Введите размер очереди (5-50): ";
        std::cin >> queue_size;
        std::cout << "Введите количество тактов (10-1000): ";
        std::cin >> ticks;
        try {
            TCluster cluster(processors, queue_size);
            cluster.Simulate(ticks);
            cluster.PrintStats();
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
        std::cout << "\nПовторить?\n1 - Да\n0 - Нет\n";
        std::cin >> choice;
    } while (choice == 1);
    return 0;
}
