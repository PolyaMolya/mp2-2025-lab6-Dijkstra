#pragma once

#include <vector>
#include <utility>

struct Edge {
	int to;
	int weight;
};

class Graph {
private:
	int n;
	std::vector<std::vector<Edge>> adj;
public:
	Graph(int vert);
	void addEdge(int u, int v, int weight);
	void readMan();
	void generRand(int edgeCount, int maxWeight);
	bool isConnec() const;
	bool nonnegativeWeight() const;
	void printGraph() const;
	std::pair<std::vector<int>, std::vector<int>> dijkstra(int start) const;
	void printShortPath(int start, int target, const std::vector<int>& dist, const std::vector<int>& prev) const;
	int getVertCount() const;
};