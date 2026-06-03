#include "Graph.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <queue>

Graph::Graph(int v) : vertices(v), adjList(v) {}

void Graph::addEdge(int from, int to, int weight) {
  if (from >= 0 && from < vertices && to >= 0 && to < vertices) {
    adjList[from].push_back({to, weight});
  }
}

void Graph::generateRandom(int edgeCount, int minWeight, int maxWeight) {
  std::srand(std::time(nullptr));
  int createdEdges = 0;
  while (createdEdges < edgeCount) {
    int from = std::rand() % vertices;
    int to = std::rand() % vertices;
    if (from != to) {
      int weight = minWeight + std::rand() % (maxWeight - minWeight + 1);
      addEdge(from, to, weight);
      createdEdges++;
    }
  }
}

void Graph::print() const {
  for (int i = 0; i < vertices; ++i) {
    std::cout << i << ": ";
    for (const auto& edge : adjList[i]) {
      std::cout << "-> " << edge.to << " (weight: " << edge.weight << ") ";
    }
    std::cout << "\n";
  }
}

int Graph::getVerticesCount() const { return vertices; }

const std::vector<Edge>& Graph::getNeighbors(int vertex) const {
  return adjList[vertex];
}

bool Graph::isConnected() const {
  if (vertices == 0) return true;
  std::vector<bool> visited(vertices, false);
  std::queue<int> q;

  q.push(0);
  visited[0] = true;
  int count = 1;

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (const auto& edge : adjList[u]) {
      if (!visited[edge.to]) {
        visited[edge.to] = true;
        count++;
        q.push(edge.to);
      }
    }
  }
  return count == vertices;
}

bool Graph::hasNegativeWeights() const {
  for (int i = 0; i < vertices; ++i) {
    for (const auto& edge : adjList[i]) {
      if (edge.weight < 0) return true;
    }
  }
  return false;
}