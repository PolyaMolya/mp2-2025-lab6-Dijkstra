#pragma once
#include <vector>

struct Edge {
	int to;
	int weight;
};
class Graph {
private:
	int verticesCount;
	std::vector<std::vector<Edge>> adjacencyList;
public:
	Graph(int vertices = 0);
	void addEdge(int from, int to, int weight);
	void printGraph() const;
	int getVerticesCount() const;
	const std::vector<Edge>& getNeighbors(int vertex) const;
	bool hasNegativeWeights() const;
	bool isConnected() const;
};

