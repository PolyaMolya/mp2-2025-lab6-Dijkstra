#pragma once
#include <vector>
#include "Graph.h"
#include "DHeap.h"

class Dijkstra {
private:
	std::vector<int> distances;
	std::vector<int> parents;
	int startVertex;
public:
	Dijkstra();
	void run(const Graph& graph, int start);
	int getDistance(int vertex) const;
	std::vector<int> getPath(int vertex) const;
	void printDistances() const;
};
