#include "Graph.h"
#include "utils.h"
#include <iostream>
#include <climits>
#include <utility>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "Лабораторная работа №6. Алгоритм Дейкстры с d-кучей\n";

    int n = safeInputInt("Введите количество вершин: ", 1, INT_MAX);
    Graph graph(n);
    int choice;

    do {
        cout << "\nМеню:\n";
        cout << "1. Ручной ввод графа\n";
        cout << "2. Автоматическая генерация графа\n";
        cout << "3. Вывести граф\n";
        cout << "4. Алгоритм Дейкстры и запрос путей\n";
        cout << "5. Выход\n";
        choice = safeInputInt("Ваш выбор: ", 1, 5);

        switch (choice) {
        case 1:
            graph.readMan();
            if (!graph.nonnegativeWeight())
                cout << "Граф содержит отрицательные веса! Алгоритм Дейкстры неприменим.\n";
            else if (!graph.isConnec())
                cout << "Граф не является связным.\n";
            else
                cout << "Граф корректен.\n";
            break;

        case 2: {
            int edges = safeInputInt("Введите количество рёбер: ", 0, INT_MAX);
            int maxW = safeInputInt("Введите максимальный вес ребра: ", 1, INT_MAX);
            graph.generRand(edges, maxW);
            if (!graph.nonnegativeWeight())
                cout << "Ошибка: сгенерированы отрицательные веса (не должно быть).\n";
            else if (!graph.isConnec())
                cout << "Сгенерированный граф не связен. Попробуйте увеличить количество рёбер.\n";
            else
                cout << "Граф успешно сгенерирован.\n";
            break;
        }

        case 3:
            graph.printGraph();
            break;

        case 4: {
            if (!graph.nonnegativeWeight()) {
                cout << "Невозможно выполнить алгоритм Дейкстры: есть отрицательные веса.\n";
                break;
            }
            if (!graph.isConnec()) {
                cout << "Предупреждение: граф не связный. Алгоритм Дейкстры найдёт пути только из стартовой вершины до достижимых.\n";
            }

            int start = safeInputInt("Введите начальную вершину (0.." + to_string(graph.getVertCount() - 1) + "): ",
                0, graph.getVertCount() - 1);

            pair<vector<int>, vector<int>> result = graph.dijkstra(start);
            vector<int> dist = result.first;
            vector<int> prev = result.second;

            int sub;
            do {
                cout << "\n--- Запрос путей ---\n";
                cout << "1. Показать путь до конкретной вершины\n";
                cout << "2. Вернуться в главное меню\n";
                sub = safeInputInt("Выбор: ", 1, 2);

                if (sub == 1) {
                    int target = safeInputInt("Введите целевую вершину (0.." + to_string(graph.getVertCount() - 1) + "): ",
                        0, graph.getVertCount() - 1);
                    graph.printShortPath(start, target, dist, prev);
                }
            } while (sub != 2);
            break;
        }

        case 5:
            cout << "Выход из программы.\n";
            break;
        }
    } while (choice != 5);

    return 0;
}