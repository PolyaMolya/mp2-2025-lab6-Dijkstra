#include "Dijkstra.h"
#include <algorithm>
#include <iostream>
#include <limits>

Dijkstra::Dijkstra() {
	startVertex = -1;
}
void Dijkstra::run(const Graph& graph, int start) {
	int n = graph.getVerticesCount();
	startVertex = start;
	distances.assign(n, std::numeric_limits<int>::max());
	parents.assign(n, -1);
	distances[start] = 0;
	DHeap heap(4);
	heap.push({ start, 0 });
	while (!heap.empty()) {
		HeapNode current = heap.top();
		heap.pop();
		int vertex = current.vertex;
		int currentDistance = current.distance;
		if (currentDistance > distances[vertex]) {
			continue;
		}
		for (const Edge& edge : graph.getNeighbors(vertex)) {
			int next = edge.to;
			int weight = edge.weight;
			int newDistance = distances[vertex] + weight;
			if (newDistance < distances[next]) {
				distances[next] = newDistance;
				parents[next] = vertex;
				heap.push({ next, newDistance });
			}
		}
	}
}
int Dijkstra::getDistance(int vertex) const {
	return distances[vertex];
}
std::vector<int> Dijkstra::getPath(int vertex) const {
	std::vector<int> path;
	while (vertex != -1) {
		path.push_back(vertex);
		vertex = parents[vertex];
	}
	std::reverse(path.begin(), path.end());
	return path;
}
void Dijkstra::printDistances() const {
	for (size_t i = 0; i < distances.size(); i++) {
		std::cout << i << " : " << distances[i] << std::endl;
	}
}