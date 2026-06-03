#pragma once

#include <vector>

#include "Graph.h"

class DijkstraSolver {
 private:
  const Graph& graph;
  std::vector<int> distances;
  std::vector<int> parent;
  int startVertex;
  const int INF = 1e9;

 public:
  DijkstraSolver(const Graph& g);

  void run(int start, int d_param = 2);
  void printPathTo(int endVertex) const;
  int getDistanceTo(int endVertex) const;
};
