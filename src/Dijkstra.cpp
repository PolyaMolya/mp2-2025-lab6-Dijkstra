#include "Dijkstra.h"

#include <algorithm>
#include <iostream>

#include "DHeap.h"

DijkstraSolver::DijkstraSolver(const Graph& g) : graph(g), startVertex(-1) {}

void DijkstraSolver::run(int start, int d_param) {
  int v = graph.getVerticesCount();
  startVertex = start;
  distances.assign(v, INF);
  parent.assign(v, -1);

  DHeap<int, int> pq(d_param);

  distances[start] = 0;
  pq.insert(start, 0);

  while (!pq.empty()) {
    auto minNode = pq.extractMin();
    int u = minNode.value;
    int d = minNode.priority;

    if (d > distances[u]) continue;

    for (const auto& edge : graph.getNeighbors(u)) {
      int to = edge.to;
      int weight = edge.weight;

      if (distances[u] + weight < distances[to]) {
        distances[to] = distances[u] + weight;
        parent[to] = u;
        pq.insert(to, distances[to]);
      }
    }
  }
}

int DijkstraSolver::getDistanceTo(int endVertex) const {
  if (endVertex < 0 || endVertex >= (int)distances.size()) return INF;
  return distances[endVertex];
}

void DijkstraSolver::printPathTo(int endVertex) const {
  if (distances[endVertex] == INF) {
    std::cout << "The path does not exist.\n";
    return;
  }

  std::cout << "Cost: " << distances[endVertex] << " | Path: ";
  std::vector<int> path;
  for (int v = endVertex; v != -1; v = parent[v]) {
    path.push_back(v);
  }
  std::reverse(path.begin(), path.end());

  for (size_t i = 0; i < path.size(); ++i) {
    std::cout << path[i] << (i + 1 == path.size() ? "" : " -> ");
  }
  std::cout << "\n";
}
