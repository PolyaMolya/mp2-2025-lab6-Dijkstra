#include <iostream>

#include "Dijkstra.h"
#include "Graph.h"

void displayMenu() {
  std::cout << "\n================ MENU ================\n"
            << "1. Display graph on screen\n"
            << "2. Run Dijkstra's algorithm (select start vertex)\n"
            << "3. Get shortest path to a vertex\n"
            << "4. Exit\n"
            << "Select an option: ";
}

int main() {
  int vertices, choice;
  std::cout << "Enter the number of vertices in the graph: ";
  std::cin >> vertices;

  Graph graph(vertices);

  std::cout << "Select graph generation mode:\n1. Manual edge input\n2. Random "
               "generation\nYour choice: ";
  std::cin >> choice;

  if (choice == 1) {
    int edges;
    std::cout << "Enter the number of edges: ";
    std::cin >> edges;
    std::cout << "Enter edges in format (from to weight):\n";
    for (int i = 0; i < edges; ++i) {
      int u, v, w;
      std::cin >> u >> v >> w;
      graph.addEdge(u, v, w);
    }
  } else {
    int edges, minW, maxW;
    std::cout
        << "Enter number of edges, min and max weight (separated by space): ";
    std::cin >> edges >> minW >> maxW;
    graph.generateRandom(edges, minW, maxW);
    std::cout << "Graph successfully generated!\n";
  }

  std::cout << "\n--- Checking Dijkstra's Algorithm Conditions ---\n";
  bool isValid = true;
  if (!graph.isConnected()) {
    std::cout << "[!] Warning: Graph is not connected (some vertices are "
                 "unreachable from vertex 0).\n";
  } else {
    std::cout << "[+] Graph connectivity condition met.\n";
  }

  if (graph.hasNegativeWeights()) {
    std::cout << "[X] Error: Graph contains negative weights. Dijkstra's "
                 "algorithm cannot be applied!\n";
    isValid = false;
  } else {
    std::cout << "[+] No negative weights detected. Dijkstra's conditions are "
                 "satisfied.\n";
  }

  DijkstraSolver solver(graph);
  bool isSolved = false;
  int d_param = 3;

  while (true) {
    displayMenu();
    std::cin >> choice;

    if (choice == 1) {
      std::cout << "\nGraph Structure (Adjacency List):\n";
      graph.print();
    } else if (choice == 2) {
      if (!isValid) {
        std::cout << "Cannot run the algorithm: graph conditions do not "
                     "satisfy Dijkstra's requirements.\n";
        continue;
      }
      int start;
      std::cout << "Select the starting vertex (0 - " << vertices - 1 << "): ";
      std::cin >> start;
      if (start >= 0 && start < vertices) {
        solver.run(start, d_param);
        isSolved = true;
        std::cout << "Calculation completed for starting vertex " << start
                  << "\n";
      } else {
        std::cout << "Invalid vertex ID.\n";
      }
    } else if (choice == 3) {
      if (!isSolved) {
        std::cout << "Please run Dijkstra's algorithm first (Option 2)!\n";
        continue;
      }
      int end;
      std::cout << "Enter the destination vertex to print the path: ";
      std::cin >> end;
      if (end >= 0 && end < vertices) {
        solver.printPathTo(end);
      } else {
        std::cout << "Invalid vertex ID.\n";
      }
    } else if (choice == 4) {
      std::cout << "Exiting the program.\n";
      break;
    }
  }
  return 0;
}