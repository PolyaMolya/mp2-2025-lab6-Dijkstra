#pragma once
#include "Graph.h"

class Creator {
public:
	static Graph createManualGraph();
	static Graph createRandomGraph(int vertices, int edges, int maxWeight);
};
