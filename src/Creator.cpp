#include "Creator.h"
#include <iostream>
#include <random>
#include <set>
#include <utility>

Graph Creator::createManualGraph() {
	int vertices;
	int edges;
	std::cout << "Enter number of vertices: ";
	std::cin >> vertices;
	std::cout << "Enter number of edges: ";
	std::cin >> edges;
	Graph graph(vertices);
	for (int i = 0; i < edges; i++) {
		int from;
		int to;
		int weight;
		std::cout << std::endl;
		std::cout << "Edge " << i + 1 << std::endl;
		std::cout << "From: ";
		std::cin >> from;
		std::cout << "To: ";
		std::cin >> to;
		std::cout << "Weight: ";
		std::cin >> weight;
		graph.addEdge(from, to, weight);
	}
	return graph;
}
Graph Creator::createRandomGraph(int vertices, int edges, int maxWeight) {
	Graph graph(vertices);
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<>weightDist(1, maxWeight);
	if (edges < vertices - 1) { 
		edges = vertices - 1; 
	}
	std::set<std::pair<int, int>> existingEdges;
	for (int i = 1; i < vertices; i++) {
		std::uniform_int_distribution<>parentDist(0, i - 1);
		int parent = parentDist(gen);
		int weight = weightDist(gen);
		graph.addEdge(parent, i, weight);
		int a = std::min(parent, i);
		int b = std::max(parent, i);
		existingEdges.insert({ a, b });
	}
	int currentEdges = vertices - 1;
	std::uniform_int_distribution<>vertexDist(0, vertices - 1);
	while (currentEdges < edges) {
		int u = vertexDist(gen);
		int v = vertexDist(gen);
		if (u == v) {
			continue;
		}
		int a = std::min(u, v);
		int b = std::max(u, v);
		if (existingEdges.count({ a, b })) {
			continue;
		}
		int weight = weightDist(gen);
		graph.addEdge(u, v, weight);
		existingEdges.insert({ a, b });
		currentEdges++;
	}
	return graph;
}