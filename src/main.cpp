#include <iostream>
#include "Dijkstra.h"
#include "Graph.h"

void showMenu() {
    std::cout << "\n================ МЕНЮ ================\n"
              << "1. Вывести граф на экран\n"
              << "2. Запустить алгоритм Дейкстры (выбор старта)\n"
              << "3. Найти кратчайший путь до вершины\n"
              << "4. Выйти из программы\n"
              << "Выберите действие: ";
}

int main() {
    int vCount, option;
    std::cout << "Введите количество вершин графа: ";
    std::cin >> vCount;

    Graph myGraph(vCount);

    std::cout << "Режим создания графа:\n1. Ввод ребер вручную\n2. Случайная генерация\nВаш выбор: ";
    std::cin >> option;

    if (option == 1) {
        int eCount;
        std::cout << "Введите количество ребер: ";
        std::cin >> eCount;
        std::cout << "Вводите ребра в формате (откуда куда вес):\n";
        for (int i = 0; i < eCount; ++i) {
            int from, to, w;
            std::cin >> from >> to >> w;
            myGraph.addEdge(from, to, w);
        }
    } else {
        int eCount, minVal, maxVal;
        std::cout << "Введите количество ребер, мин. и макс. вес (через пробел): ";
        std::cin >> eCount >> minVal >> maxVal;
        myGraph.generateRandom(eCount, minVal, maxVal);
        std::cout << "Граф успешно сгенерирован!\n";
    }

    std::cout << "\n--- Проверка условий для алгоритма Дейкстры ---\n";
    bool canRun = true;
    if (!myGraph.isConnected()) {
        std::cout << "[!] Предупреждение: Граф не является связным (не все вершины достижимы из 0).\n";
    } else {
        std::cout << "[+] Граф связный.\n";
    }

    if (myGraph.hasNegativeWeights()) {
        std::cout << "[X] Ошибка: Найдены отрицательные веса. Дейкстра не сработает!\n";
        canRun = false;
    } else {
        std::cout << "[+] Отрицательных весов нет. Условия выполнены.\n";
    }

    DijkstraSolver solver(myGraph);
    bool executed = false;
    int heapD = 3;

    while (true) {
        showMenu();
        std::cin >> option;

        if (option == 1) {
            std::cout << "\nСтруктура графа:\n";
            myGraph.print();
        } else if (option == 2) {
            if (!canRun) {
                std::cout << "Отказ: граф не соответствует требованиям алгоритма.\n";
                continue;
            }
            int sNode;
            std::cout << "Укажите начальную вершину (0 - " << vCount - 1 << "): ";
            std::cin >> sNode;
            if (sNode >= 0 && sNode < vCount) {
                solver.run(sNode, heapD);
                executed = true;
                std::cout << "Алгоритм выполнен для стартовой вершины " << sNode << "\n";
            } else {
                std::cout << "Неверный номер вершины.\n";
            }
        } else if (option == 3) {
            if (!executed) {
                std::cout << "Сначала нужно запустить алгоритм (Пункт 2)!\n";
                continue;
            }
            int target;
            std::cout << "Введите целевую вершину для вывода маршрута: ";
            std::cin >> target;
            if (target >= 0 && target < vCount) {
                solver.printPathTo(target);
            } else {
                std::cout << "Неверный номер вершины.\n";
            }
        } else if (option == 4) {
            std::cout << "Завершение работы.\n";
            break;
        }
    }
    return 0;
}