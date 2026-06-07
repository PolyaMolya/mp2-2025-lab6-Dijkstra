#pragma once
#include <vector>

struct Edge {
    int to;
    int weight;
};

class Graph {
private:
    int numVertices;
    std::vector<std::vector<Edge>> adjList;

public:
    Graph(int v);

    void addEdge(int from, int to, int weight);
    void generateRandom(int edgesCount, int minW, int maxW);
    void print() const;

    int getVerticesCount() const;
    const std::vector<Edge>& getNeighbors(int v) const;

    bool isConnected() const;
    bool hasNegativeWeights() const;
};