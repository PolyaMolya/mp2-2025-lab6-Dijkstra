#include "Dijkstra.h"
#include <algorithm>
#include <iostream>
#include "DHeap.h"

DijkstraSolver::DijkstraSolver(const Graph& graph) : g(graph), startNode(-1) {}

void DijkstraSolver::run(int start, int d_param) {
    int n = g.getVerticesCount();
    startNode = start;
    dist.assign(n, MAX_DIST);
    prev.assign(n, -1);

    DHeap<int, int> pq(d_param);

    dist[start] = 0;
    pq.insert(start, 0);

    while (!pq.empty()) {
        auto current = pq.extractMin();
        int u = current.value;
        int currentDist = current.priority;

        if (currentDist > dist[u]) continue;

        for (const auto& edge : g.getNeighbors(u)) {
            int v = edge.to;
            int weight = edge.weight;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.insert(v, dist[v]);
            }
        }
    }
}

int DijkstraSolver::getDistanceTo(int endNode) const {
    if (endNode < 0 || endNode >= (int)dist.size()) return MAX_DIST;
    return dist[endNode];
}

void DijkstraSolver::printPathTo(int endNode) const {
    if (dist[endNode] == MAX_DIST) {
        std::cout << "Путь не найден.\n";
        return;
    }

    std::cout << "Стоимость: " << dist[endNode] << " | Маршрут: ";
    std::vector<int> path;
    for (int v = endNode; v != -1; v = prev[v]) {
        path.push_back(v);
    }
    std::reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i] << (i + 1 == path.size() ? "" : " -> ");
    }
    std::cout << "\n";
}