#include "Dijkstra.h"
#include "Graph.h"
#include <iostream>

void clearInput() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
  srand(static_cast<unsigned int>(time(nullptr)));

  Graph graph;
  DijkstraSolver *solver = nullptr;
  int d_param = 3;

  std::cout << "Enter the d parameter for the d-heap: ";
  if (!(std::cin >> d_param) || d_param < 2) {
    d_param = 3;
    clearInput();
  }

  while (true) {
    std::cout << "1. Set the graph manually\n";
    std::cout << "2. Generate a graph automatically\n";
    std::cout << "3. Display the graph on the screen\n";
    std::cout << "4. Select a starting point and run the algorithm\n";
    std::cout << "5. Request the shortest route and cost to a point\n";
    std::cout << "0. Exit\n";
    std::cout << "Select an action: ";

    int choice;
    if (!(std::cin >> choice)) {
      clearInput();
      continue;
    }

    if (choice == 0)
      break;

    switch (choice) {
    case 1: {
      int vertices, edges;
      std::cout << "Enter the number of vertices: ";
      std::cin >> vertices;
      std::cout << "Enter the number of edges: ";
      std::cin >> edges;

      if (vertices <= 0 || edges < 0) {
        std::cout << "Incorrect number of vertices/edges.\n";
        break;
      }

      graph.resize(vertices);
      std::cout << "Enter the edges in the format (from where to where weight):\n";
      for (int i = 0; i < edges; ++i) {
        int u, v;
        double w;
        std::cin >> u >> v >> w;
        if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
          graph.addEdge(u, v, w);
        } else {
          std::cout
              << "Error. Vertex limit exceeded. Re-enter the edge.\n";
          i--;
        }
      }
      delete solver;
      solver = nullptr;
      std::cout << "The graph was saved successfully.\n";
      break;
    }
    case 2: {
      int vertices, edges;
      double min_w, max_w;
      std::cout << "Enter the number of vertices: ";
      std::cin >> vertices;
      std::cout << "Enter the number of edges: ";
      std::cin >> edges;
      std::cout << "Enter min and max weight (separated by spaces): ";
      std::cin >> min_w >> max_w;

      if (vertices <= 0 || edges < vertices - 1 || min_w > max_w) {
        std::cout << "Error: Connectivity requires a minimum of (V-1) edges and min_w "
                     "<= max_w!\n";
        break;
      }

      graph.resize(vertices);
      graph.generateRandom(edges, min_w, max_w);
      delete solver;
      solver = nullptr;
      std::cout << "Connected random graph successfully generated.\n";
      break;
    }
    case 3:
      if (graph.getVerticesCount() == 0)
        std::cout << "The graph has not yet been created.\n";
      else
        graph.print();
      break;
    case 4: {
      if (graph.getVerticesCount() == 0) {
        std::cout << "Error: The graph is empty.\n";
        break;
      }
      if (!graph.isConnected()) {
        std::cout << "Error: The graph is not connected.\n";
        break;
      }
      if (graph.hasNegativeWeights()) {
        std::cout << "Error: Graph contains negative weights! Dijkstra is not "
                     "applicable.\n";
        break;
      }
      std::cout << "The tests were passed successfully.\n";

      int start;
      std::cout << "Enter the starting vertex (0 - "
                << graph.getVerticesCount() - 1 << "): ";
      std::cin >> start;

      delete solver;
      solver = new DijkstraSolver(graph, d_param);
      if (solver->run(start)) {
        std::cout << "Calculations completed successfully.\n";
      } else {
        std::cout << "Failed to run the algorithm.\n";
      }
      break;
    }
    case 5: {
      if (!solver || !solver->isCalculated()) {
        std::cout << "Error: Please perform the calculation first.\n";
        break;
      }
      int dest;
      std::cout << "Enter the ending vertex: ";
      std::cin >> dest;

      if (dest < 0 || dest >= graph.getVerticesCount()) {
        std::cout << "There is no such vertex in the graph.\n";
        break;
      }

      double dist = solver->getDistance(dest);
      if (dist == std::numeric_limits<double>::infinity()) {
        std::cout << "To the top " << dest << " impossible to reach.\n";
      } else {
        std::cout << "The cost from " << solver->getStartVertex() << " to "
                  << dest << " is: " << dist << "\n";
        std::vector<int> path = solver->getPath(dest);
        std::cout << "Path: ";
        for (size_t i = 0; i < path.size(); ++i) {
          std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
        }
        std::cout << "\n";
      }
      break;
    }
    default:
      std::cout << "Incorrect menu selection.\n";
      break;
    }
  }

  delete solver;
  return 0;
}