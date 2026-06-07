#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "DHeap.h"
#include "Dijkstra.h"
#include "Graph.h"

TEST(HeapTesting, ConstructorValidatesArity) {
    EXPECT_NO_THROW((DHeap<int, int>(3)));
}

TEST(HeapTesting, EmptyStateThrows) {
    DHeap<char, double> h(3);
    EXPECT_THROW(h.extractMin(), std::runtime_error);
}

TEST(HeapTesting, InsertExtractSingle) {
    DHeap<std::string, int> h(4);
    h.insert("NodeA", 42);
    EXPECT_EQ(h.extractMin().value, "NodeA");
}

TEST(HeapTesting, OrderValidation) {
    DHeap<int, int> h(2);
    h.insert(100, 50);
    h.insert(400, 5);
    EXPECT_EQ(h.extractMin().value, 400);
}

TEST(HeapTesting, NegativePriorityOrder) {
    DHeap<int, int> h(3);
    h.insert(1, -5);
    h.insert(2, -10);
    EXPECT_EQ(h.extractMin().value, 2);
}

TEST(GraphTesting, VertexCountCorrect) {
    Graph graph(15);
    EXPECT_EQ(graph.getVerticesCount(), 15);
}

TEST(GraphTesting, EdgeCountAfterAdd) {
    Graph graph(3);
    graph.addEdge(0, 1, 10);
    EXPECT_EQ(graph.getNeighbors(0).size(), 1);
}

TEST(GraphTesting, ConnectivityTrue) {
    Graph graph(4);
    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 1);
    graph.addEdge(2, 3, 1);
    EXPECT_TRUE(graph.isConnected());
}

TEST(GraphTesting, ConnectivityFalse) {
    Graph graph(4);
    graph.addEdge(0, 1, 2);
    EXPECT_FALSE(graph.isConnected());
}

TEST(GraphTesting, NegativeWeightsDetected) {
    Graph graph(3);
    graph.addEdge(0, 1, 5);
    graph.addEdge(1, 2, -1);
    EXPECT_TRUE(graph.hasNegativeWeights());
}

TEST(DijkstraTesting, PathToSelfCostZero) {
    Graph graph(3);
    DijkstraSolver dijkstra(graph);
    dijkstra.run(0, 2);
    EXPECT_EQ(dijkstra.getDistanceTo(0), 0);
}

TEST(DijkstraTesting, PathCostCorrect) {
    Graph graph(3);
    graph.addEdge(0, 1, 10);
    graph.addEdge(1, 2, 5);
    DijkstraSolver dijkstra(graph);
    dijkstra.run(0, 2);
    EXPECT_EQ(dijkstra.getDistanceTo(2), 15);
}

TEST(DijkstraTesting, PathSelectionCorrect) {
    Graph graph(4);
    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 3, 10);
    graph.addEdge(0, 2, 2);
    graph.addEdge(2, 3, 2);
    DijkstraSolver dijkstra(graph);
    dijkstra.run(0, 3);
    EXPECT_EQ(dijkstra.getDistanceTo(3), 4);
}

TEST(DijkstraTesting, UnreachableReturnsMax) {
    Graph graph(3);
    DijkstraSolver dijkstra(graph);
    dijkstra.run(0, 2);
    EXPECT_GE(dijkstra.getDistanceTo(2), 1e9);
}

TEST(DijkstraTesting, ZeroCostEdges) {
    Graph graph(3);
    graph.addEdge(0, 1, 0);
    graph.addEdge(1, 2, 0);
    DijkstraSolver dijkstra(graph);
    dijkstra.run(0, 2);
    EXPECT_EQ(dijkstra.getDistanceTo(2), 0);
}
