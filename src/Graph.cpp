#include "Graph.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <queue>

Graph::Graph(int v) : numVertices(v), adjList(v) {}

void Graph::addEdge(int from, int to, int weight) {
    if (from >= 0 && from < numVertices && to >= 0 && to < numVertices) {
        adjList[from].push_back({to, weight});
    }
}

void Graph::generateRandom(int edgesCount, int minW, int maxW) {
    std::srand(std::time(nullptr));
    int count = 0;
    while (count < edgesCount) {
        int u = std::rand() % numVertices;
        int v = std::rand() % numVertices;
        if (u != v) {
            int w = minW + std::rand() % (maxW - minW + 1);
            addEdge(u, v, w);
            count++;
        }
    }
}

void Graph::print() const {
    for (int i = 0; i < numVertices; ++i) {
        std::cout << "Вершина " << i << ": ";
        for (const auto& e : adjList[i]) {
            std::cout << "-> " << e.to << " (вес: " << e.weight << ") ";
        }
        std::cout << "\n";
    }
}

int Graph::getVerticesCount() const { return numVertices; }

const std::vector<Edge>& Graph::getNeighbors(int v) const {
    return adjList[v];
}

bool Graph::isConnected() const {
    if (numVertices == 0) return true;
    std::vector<bool> visited(numVertices, false);
    std::queue<int> q;

    q.push(0);
    visited[0] = true;
    int visitedCount = 1;

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        for (const auto& e : adjList[curr]) {
            if (!visited[e.to]) {
                visited[e.to] = true;
                visitedCount++;
                q.push(e.to);
            }
        }
    }
    return visitedCount == numVertices;
}

bool Graph::hasNegativeWeights() const {
    for (int i = 0; i < numVertices; ++i) {
        for (const auto& e : adjList[i]) {
            if (e.weight < 0) return true;
        }
    }
    return false;
}
