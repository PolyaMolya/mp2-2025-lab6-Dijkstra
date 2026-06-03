#include <iostream>
#include <vector>
#include "Graph.h"
#include "Creator.h"
#include "Dijkstra.h"

int main() {
	Graph graph;
	Dijkstra dijkstra;
	bool graphCreated = false;
	bool dijkstraExecuted = false;
	int choice;
	do {
		std::cout << " ===== MENU ===== " << std::endl;
		std::cout << "1. Create graph manually" << std::endl;
		std::cout << "2. Generate random graph" << std::endl;
		std::cout << "3. Print graph" << std::endl;
		std::cout << "4. Check graph" << std::endl;
		std::cout << "5. Run Dijkstra" << std::endl;
		std::cout << "6. Get path cost" << std::endl;
		std::cout << "7. Get shortest path" << std::endl;
		std::cout << "8. Print all distances" << std::endl;
		std::cout << "0. Exit" << std::endl;
		std::cout << std::endl;
		std::cout << "Choice: ";
		std::cin >> choice;
		switch (choice) {
		case 1: {
			graph = Creator::createManualGraph();
			graphCreated = true;
			dijkstraExecuted = false;
			break;
		}
		case 2: {
			int vertices;
			int edges;
			int maxWeight;
			std::cout << "Vertices: ";
			std::cin >> vertices;
			std::cout << "Edges: ";
			std::cin >> edges;
			std::cout << "Max weight: ";
			std::cin >> maxWeight;
			graph = Creator::createRandomGraph(vertices, edges, maxWeight);
			graphCreated = true;
			dijkstraExecuted = false;
			std::cout << "Graph generated." << std::endl;
			break;
		}
		case 3: {
			if (!graphCreated) {
				std::cout << "Graph not created." << std::endl;
				break;
			}
			graph.printGraph();
			break;
		}
		case 4: {
			if (!graphCreated) {
				std::cout << "Graph not created." << std::endl;
				break;
			}
			if (graph.isConnected()) {
				std::cout << "Graph is connected." << std::endl;
			}
			else {
				std::cout << "Graph is not connected." << std::endl;
			}
			if (graph.hasNegativeWeights()) {
				std::cout << "Graph contains negative weights." << std::endl;
			}
			else {
				std::cout << "Graph satisfies Dijkstra conditions." << std::endl;
			}
			break;
		}
		case 5: {
			if (!graphCreated) {
				std::cout << "Graph not created." << std::endl;
				break;
			}
			if (!graph.isConnected()) {
				std::cout << "Graph is not connected." << std::endl;
				break;
			}
			if (graph.hasNegativeWeights()) {
				std::cout << "Graph contains negative weights." << std::endl;
				break;
			}
			int startVertex;
			std::cout << "Start vertex: ";
			std::cin >> startVertex;
			if (startVertex < 0 || startVertex >= graph.getVerticesCount()) {
				std::cout << "Invalid vertex." << std::endl;
				break;
			}
			dijkstra.run(graph, startVertex);
			dijkstraExecuted = true;
			std::cout << "Dijkstra completed." << std::endl;
			break;
		}
		case 6: {
			if (!dijkstraExecuted) {
				std::cout << "Run Dijkstra first." << std::endl;
				break;
			}
			int vertex;
			std::cout << "Destination vertex: ";
			std::cin >> vertex;
			std::cout << "Distance = " << dijkstra.getDistance(vertex) << std::endl;
			break;
		}
		case 7: {
			if (!dijkstraExecuted) {
				std::cout << "Run Dijkstra first." << std::endl;
				break;
			}
			int vertex;
			std::cout << "Destination vertex: ";
			std::cin >> vertex;
			std::vector<int> path = dijkstra.getPath(vertex);
			std::cout << "Path: ";
			for (size_t i = 0; i < path.size(); i++) {
				std::cout << path[i];
				if (i + 1 < path.size()) {
					std::cout << " -> ";
				}
			}
			std::cout << std::endl;
			break;
		}
		case 8: {
			if (!dijkstraExecuted) {
				std::cout << "Run Dijkstra first." << std::endl;
				break;
			}
			dijkstra.printDistances();
			break;
		}
		case 0: {
			std::cout << "Program finished!" << std::endl;
			break;
		}
		default: {
			std::cout << "Invalid option." << std::endl;
			break;
		}
		}
	} while (choice != 0);
	return 0;
}