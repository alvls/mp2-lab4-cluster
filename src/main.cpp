#include "tcluster.h"
#include <iostream>
#include <locale>

int main() {
    setlocale(LC_ALL, "Russian");
    while (true) {
        int P, Q, T;
        double tr;
        std::cout << "Процессоры P (1-64):     "; std::cin >> P;
        std::cout << "Очередь Q (5-50):        "; std::cin >> Q;
        std::cout << "Такты T (1-1000):        "; std::cin >> T;
        std::cout << "Порог tr (0..1):         "; std::cin >> tr;
        try {
            TCluster cluster(P, Q);
            cluster.SetProbability(tr);
            cluster.Simulate(T);
            cluster.PrintStats();
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
        std::cout << "\nЗавершить? 1-да, 2-нет: ";
        int a; std::cin >> a;
        if (a == 1) break;
    }
    return 0;
}
