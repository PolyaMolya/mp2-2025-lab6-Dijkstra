#include "Dijkstra.h"

DijkstraSolver::DijkstraSolver(const Graph &g, int d_val)
    : graph(g), start_vertex(-1), calculated(false), d_param(d_val) {}

bool DijkstraSolver::run(int start) {
  int n = graph.getVerticesCount();
  if (start < 0 || start >= n)
    return false;
  if (graph.hasNegativeWeights())
    return false;

  start_vertex = start;
  distances.assign(n, std::numeric_limits<double>::infinity());
  parents.assign(n, -1);

  DHeap heap(n, d_param);

  distances[start] = 0;
  for (int i = 0; i < n; ++i) {
    heap.insert(i, distances[i]);
  }

  while (!heap.empty()) {
    int u = heap.extractMin();

    if (distances[u] == std::numeric_limits<double>::infinity())
      break;

    for (const auto &edge : graph.getAdjList()[u]) {
      int v = edge.dest;
      double weight = edge.weight;

      if (distances[u] + weight < distances[v]) {
        distances[v] = distances[u] + weight;
        parents[v] = u;
        heap.decreaseKey(v, distances[v]);
      }
    }
  }

  calculated = true;
  return true;
}

double DijkstraSolver::getDistance(int end) const {
  if (!calculated || end < 0 || end >= distances.size()) {
    return std::numeric_limits<double>::infinity();
  }
  return distances[end];
}

std::vector<int> DijkstraSolver::getPath(int end) const {
  std::vector<int> path;
  if (!calculated || end < 0 || end >= parents.size() ||
      distances[end] == std::numeric_limits<double>::infinity()) {
    return path;
  }

  for (int v = end; v != -1; v = parents[v]) {
    path.push_back(v);
  }
  std::reverse(path.begin(),
               path.end());
  return path;
}