#pragma once
#include <vector>
#include "Graph.h"

class DijkstraSolver {
private:
    const Graph& g;
    std::vector<int> dist;
    std::vector<int> prev;
    int startNode;
    const int MAX_DIST = 1e9;

public:
    DijkstraSolver(const Graph& graph);

    void run(int start, int d_param = 2);
    void printPathTo(int endNode) const;
    int getDistanceTo(int endNode) const;
};