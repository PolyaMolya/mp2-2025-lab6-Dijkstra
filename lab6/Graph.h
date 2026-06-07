#pragma once

#include <cstdlib>
#include <iostream>
#include <queue>
#include <vector>

struct Edge {
  int dest;
  double weight;
};

class Graph {
private:
  int num_vertex;
  std::vector<std::vector<Edge>> list; // Adjacency List

public:
  Graph(int vertex = 0);
  void resize(int vertex);
  void addEdge(int from, int to, double weight);
  void clear();

  int getVerticesCount() const;
  const std::vector<std::vector<Edge>> &getAdjList() const; // access to private

  void generateRandom(int edges_count, double min_w, double max_w);
  bool isConnected() const;
  bool hasNegativeWeights() const;
  void print() const;
};