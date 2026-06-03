#include "Graph.h"
#include <iostream>
#include <queue>

Graph::Graph(int vertices) {
	verticesCount = vertices;
	adjacencyList.resize(vertices);
}
void Graph::addEdge(int from, int to, int weight) {
	adjacencyList[from].push_back({ to, weight });
	adjacencyList[to].push_back({ from, weight });
}
int Graph::getVerticesCount() const {
	return verticesCount;
}
const std::vector<Edge>& Graph::getNeighbors(int vertex) const {
	return adjacencyList[vertex];
}
void Graph::printGraph() const {
	for (int i = 0; i < verticesCount; i++) {
		std::cout << i << ": ";
		for (const Edge& edge : adjacencyList[i]) {
			std::cout << "(" << edge.to << ", " << edge.weight << ") ";
		}
		std::cout << std::endl;
	}
}
bool Graph::hasNegativeWeights() const {
	for (const auto& edges : adjacencyList) {
		for (const Edge& edge : edges) {
			if (edge.weight < 0) {
				return true;
			}
		}
	}
	return false;
}
bool Graph::isConnected() const {
	if (verticesCount == 0) {
		return true;
	}
	std::vector<bool> visited(verticesCount, false);
	std::queue<int> q;
	visited[0] = true;
	q.push(0);
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		for (const Edge& edge : adjacencyList[current]) {
			if (!visited[edge.to]) {
				visited[edge.to] = true;
				q.push(edge.to);
			}
		}
	}
	for (bool wasVisited : visited) {
		if (!wasVisited) {
			return false;
		}
	}
	return true;
}