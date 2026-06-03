#pragma once

#include <vector>

struct Edge {
  int to;
  int weight;
};

class Graph {
 private:
  int vertices;
  std::vector<std::vector<Edge>> adjList;

 public:
  Graph(int v);

  void addEdge(int from, int to, int weight);
  void generateRandom(int edgeCount, int minWeight, int maxWeight);
  void print() const;

  int getVerticesCount() const;
  const std::vector<Edge>& getNeighbors(int vertex) const;

  bool isConnected() const;
  bool hasNegativeWeights()
      const;
};
