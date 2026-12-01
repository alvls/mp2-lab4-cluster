#include <gtest/gtest.h>
#include <iostream>
#include <clocale>
#include <cstring>
#include <limits>   
#include "../include/Cluster.h"

void RunConsoleMode() {
    setlocale(LC_ALL, "Russian");
    
    int again = 1;
    while (again == 1) {
        int servers = 0, qsize = 0, ticks = 0;

        
        std::cout << "Введите количество серверов (от 1 до 64): "; 
        std::cin >> servers;
        if (servers < 1 || servers > 64) {
            std::cout << "Ошибка: Количество серверов должно быть от 1 до 64.\n";
            std::cout << "Пожалуйста, введите параметры заново.\n\n";
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            continue; 
        }

      
        std::cout << "Введите размер очереди (от 5 до 50): "; 
        std::cin >> qsize;
        if (qsize < 5 || qsize > 50) {
            std::cout << "Ошибка: Размер очереди должен быть от 5 до 50.\n";
            std::cout << "Пожалуйста, введите параметры заново.\n\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cout << "Введите количество тактов (от 10 до 1000): "; 
        std::cin >> ticks;
        if (ticks < 10 || ticks > 1000) {
            std::cout << "Ошибка: Количество тактов должно быть от 10 до 1000.\n";
            std::cout << "Пожалуйста, введите параметры заново.\n\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        
        try {
            Cluster cluster(servers, qsize);
            cluster.simulate(ticks);
            
            std::cout << "\n--- Результаты симуляции ---\n";
            std::cout << "1) Появилось задач:     " << cluster.getCreatedCount() << "\n";
            std::cout << "2) Отказов:             " << cluster.getRejectedCount() << "\n";
            std::cout << "3) Выполнено:           " << cluster.getCompletedCount() << "\n";
            std::cout << "4) Не выполнено:        " << (cluster.getCreatedCount() - cluster.getCompletedCount()) << "\n";
            std::cout << "5) Осталось в очереди:  " << cluster.getQueueSize() << "\n";
            std::cout << "6) Тактов простоя:      " << cluster.getIdleTicks() << "\n";
            std::cout << "Средняя загрузка:       " << cluster.getAverageLoad() << "%\n";
            
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n\n";
            continue;
        }
        
        std::cout << "\nПовторить запуск? (1 - Да, 0 - Нет): ";
        std::cin >> again;
        std::cout << "\n";
    }
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--console") == 0) {
        RunConsoleMode();
        return 0;
    }
    
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}