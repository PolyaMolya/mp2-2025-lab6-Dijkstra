#include  <math.h>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <sstream>
#include <string>
#include <set>
#include "Graphs.h"



int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Graph graph;
    bool dijkstraReady = false;
    std::vector<size_t> distances;
    std::vector<int> predecessors;
    size_t startVertex = 0;

    while (true) {
        std::cout << "Menu: " << std::endl
            << "1. Enter graph" << std::endl
            << "2. Generate random graph" << std::endl
            << "3. Show graph" << std::endl
            << "4. Check conditions of Djeykstra" << std::endl
            << "5. GO Djeykstra" << std::endl
            << "6. Shortest path to verh" << std::endl
            << "Choose the action: ";
        int choice;
        std::cin >> choice;

        switch (choice) {
        case 1: {   
            std::cout << "Amout of verh: ";
            size_t n;
            std::cin >> n;
            std::cin.ignore();
            graph = Graph(n);
            std::cout << "Enter edge in format: <from> <to> <weight>" << std::endl
                << "for exit enter 0" << std::endl;
            std::string input;
            while (true) {
                std::cout << "edge: ";
                std::getline(std::cin, input);
                if (input == "0") break;
                std::istringstream iss(input);
                size_t from, to, weight;
                if (iss >> from >> to >> weight) {
                    if (from < n && to < n) {
                        graph.add_veth(from, to, weight);
                        std::cout << "Added: " << from << " -> " << to << " (weight " << weight << ")" << std::endl;
                    }
                    else {
                        std::cout << "ERROR: index of verh should be from 0 to " << n - 1 << std::endl;
                    }
                }
                else {
                    std::cout << "ERROR. try again" << std::endl;
                }
            }
            dijkstraReady = false;
            std::cout << "Graph created." << std::endl;
            break;
        }
        case 2: {  
            std::cout << "Amout of verhs: ";
            size_t n;
            std::cin >> n;
            std::cout << "Amout of edges: ";
            size_t m;
            std::cin >> m;
            std::cout << "MAX weight of edges: ";
            size_t maxW;
            std::cin >> maxW;
            std::cin.ignore();

            const size_t maxEdges = n * (n - 1);
            if (m > maxEdges) {
                std::cout << "To mush edges requested. Would generated only"
                    << maxEdges <<  std::endl;
                m = maxEdges;
            }

            graph = Graph(n);   
            std::set<std::pair<size_t, size_t>> usedEdges;   

            if (n > 1 && m > 0) {
                size_t added = 0;
                while (added < m) {
                    size_t from = rand() % n;
                    size_t to = rand() % n;
                    if (from == to) continue;                    
                    auto edge = std::make_pair(from, to);
                    if (usedEdges.find(edge) != usedEdges.end())  
                        continue;

                    size_t w = rand() % maxW + 1;
                    graph.add_veth(from, to, w);
                    usedEdges.insert(edge);
                    ++added;
                }
            }
            std::cout << "Graph generated" << std::endl;
            dijkstraReady = false;
            break;
        }
        case 3:    
            if (graph.getSize() >= 1) graph.print();
            else std::cout << "Graph dont creat." << std::endl << graph.getSize();
            break;
        case 4:     
            if (graph.getSize() >= 1) {
                if (graph.conditions())
                    std::cout << "Conditions are met." << std::endl;
                else
                    std::cout << "Conditions arent met." << std::endl;
            }
            else {
                std::cout << "Graph dont creat." << std::endl;
            }
            break;
        case 5:     
            if (graph.getSize() < 1) {
                std::cout << "Graph dont creat." << std::endl;
                break;
            }
            std::cout << "Start (0.." << graph.getSize() - 1 << "): ";
            std::cin >> startVertex;
            std::cin.ignore();
            if (startVertex >= graph.getSize() ) {
                std::cout << "ERROR. False index." << std::endl;
                break;
            }
            graph.djeykstra(startVertex, distances, predecessors);
            dijkstraReady = true;
            std::cout << "Shorted weight from" << startVertex << std::endl;
            for (size_t i = 0; i < distances.size(); ++i) {
                std::cout << "to " << i << ": ";
                if (distances[i] == INFINITY)
                    std::cout << "inf";
                else
                    std::cout << distances[i];
                std::cout << std::endl;
            }
            break;
        case 6:     
            if (!dijkstraReady) {
                std::cout << "Firstly start Diykstra." << std::endl;
                break;
            }
            std::cout << "Finish (0.." << graph.getSize() - 1 << "): ";
            size_t target;
            std::cin >> target;
            std::cin.ignore();
            if (target >= graph.getSize()) {
                std::cout << "ERROR. False index" << std::endl;
                break;
            }
            if (distances[target] == std::numeric_limits<size_t>::max()) {
                std::cout << "Path: inf" << std::endl;
            }
            else {
                std::cout << "Weith of path: " << distances[target] << std::endl;
                std::vector<size_t> path;
                for (int v = target; v != -1; v = predecessors[v])
                    path.push_back(static_cast<size_t>(v));
                std::reverse(path.begin(), path.end());
                std::cout << "Path: ";
                for (size_t i = 0; i < path.size(); ++i) {
                    if (i > 0) std::cout << " -> ";
                    std::cout << path[i];
                }
                std::cout << std::endl;
            }
            break;
        
        default:
            std::cout << "ERROR. Try again" << std::endl;
        }
    }
}