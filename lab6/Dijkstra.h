#pragma once

#include "DHeap.h"
#include "Graph.h"
#include <algorithm>
#include <limits>
#include <vector>

class DijkstraSolver {
private:
  const Graph &graph;
  int start_vertex;
  std::vector<double> distances;
  std::vector<int> parents;
  bool calculated;
  int d_param;

public:
  DijkstraSolver(const Graph &g, int d_val = 3);
  bool run(int start);
  double getDistance(int end) const;
  std::vector<int> getPath(int end) const;
  bool isCalculated() const { return calculated; }
  int getStartVertex() const { return start_vertex; }
};