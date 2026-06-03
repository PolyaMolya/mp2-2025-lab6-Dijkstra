#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "DHeap.h"
#include "Dijkstra.h"
#include "Graph.h"

TEST(DHeapTest, ConstructorValidAndInvalid) {
  EXPECT_NO_THROW((DHeap<int, int>(3)));
  EXPECT_NO_THROW((DHeap<int, int>(2)));
  EXPECT_THROW((DHeap<int, int>(1)), std::invalid_argument);
  EXPECT_THROW((DHeap<int, int>(0)), std::invalid_argument);
}

TEST(DHeapTest, EmptyStateBehavior) {
  DHeap<char, double> heap(3);
  EXPECT_TRUE(heap.empty());
  EXPECT_THROW(heap.extractMin(), std::runtime_error);
}

TEST(DHeapTest, SingleElementInsertExtract) {
  DHeap<std::string, int> heap(4);
  heap.insert("A", 42);
  EXPECT_FALSE(heap.empty());

  auto node = heap.extractMin();
  EXPECT_EQ(node.value, "A");
  EXPECT_EQ(node.priority, 42);
  EXPECT_TRUE(heap.empty());
}

TEST(DHeapTest, StrictOrdering) {
  DHeap<int, int> heap(2);
  heap.insert(100, 50);
  heap.insert(200, 10);
  heap.insert(300, 30);
  heap.insert(400, 5);

  EXPECT_EQ(heap.extractMin().value, 400);
  EXPECT_EQ(heap.extractMin().value, 200);
  EXPECT_EQ(heap.extractMin().value, 300);
  EXPECT_EQ(heap.extractMin().value, 100);
}

TEST(DHeapTest, IdenticalPriorities) {
  DHeap<int, int> heap(3);
  heap.insert(1, 10);
  heap.insert(2, 10);
  heap.insert(3, 10);

  EXPECT_NO_THROW({
    heap.extractMin();
    heap.extractMin();
    heap.extractMin();
  });
  EXPECT_TRUE(heap.empty());
}

TEST(DHeapTest, LargeVolumeStressTest) {
  DHeap<int, int> heap(5);
  int count = 500;

  for (int i = count; i > 0; --i) {
    heap.insert(i, i);
  }

  int last_priority = -1;
  for (int i = 1; i <= count; ++i) {
    auto node = heap.extractMin();
    EXPECT_GE(node.priority, last_priority);
    last_priority = node.priority;
  }
  EXPECT_TRUE(heap.empty());
}

TEST(DHeapTest, NegativePriorities) {
  DHeap<int, int> heap(3);
  heap.insert(1, -5);
  heap.insert(2, -10);
  heap.insert(3, 0);

  EXPECT_EQ(heap.extractMin().value, 2);
  EXPECT_EQ(heap.extractMin().value, 1);
}

TEST(GraphTest, BasicProperties) {
  Graph g(15);
  EXPECT_EQ(g.getVerticesCount(), 15);
  EXPECT_TRUE(g.getNeighbors(0).empty());
}

TEST(GraphTest, SelfLoopsAndDuplicateEdges) {
  Graph g(3);
  g.addEdge(0, 0, 5);
  g.addEdge(0, 1, 10);
  g.addEdge(0, 1, 2);

  EXPECT_EQ(g.getNeighbors(0).size(), 3);
}

TEST(GraphTest, ConnectivityLinearSuccess) {
  Graph g(4);
  g.addEdge(0, 1, 1);
  g.addEdge(1, 2, 1);
  g.addEdge(2, 3, 1);
  EXPECT_TRUE(g.isConnected());
}

TEST(GraphTest, ConnectivityIsolatedVertex) {
  Graph g(4);
  g.addEdge(0, 1, 2);
  g.addEdge(1, 2, 3);
  EXPECT_FALSE(g.isConnected());
}

TEST(GraphTest, NegativeWeightsFalseWhenAllPositive) {
  Graph g(3);
  g.addEdge(0, 1, 100);
  g.addEdge(1, 2, 0);
  EXPECT_FALSE(g.hasNegativeWeights());
}

TEST(GraphTest, NegativeWeightsTrueWhenFound) {
  Graph g(3);
  g.addEdge(0, 1, 5);
  g.addEdge(1, 2, -1);
  EXPECT_TRUE(g.hasNegativeWeights());
}

TEST(DijkstraTest, SourceToItself) {
  Graph g(3);
  g.addEdge(0, 1, 5);
  g.addEdge(1, 2, 5);

  DijkstraSolver solver(g);
  solver.run(0, 2);

  EXPECT_EQ(solver.getDistanceTo(0), 0);
}

TEST(DijkstraTest, StandardShortestPath) {
  Graph g(3);
  g.addEdge(0, 1, 10);
  g.addEdge(1, 2, 5);
  g.addEdge(0, 2, 99);

  DijkstraSolver solver(g);
  solver.run(0, 2);

  EXPECT_EQ(solver.getDistanceTo(2), 15);
}

TEST(DijkstraTest, AlternativePathSelection) {
  Graph g(4);
  g.addEdge(0, 1, 1);
  g.addEdge(1, 3, 10);
  g.addEdge(0, 2, 2);
  g.addEdge(2, 3, 2);

  DijkstraSolver solver(g);
  solver.run(0, 3);

  EXPECT_EQ(solver.getDistanceTo(3), 4);
}

TEST(DijkstraTest, UnreachableDestination) {
  Graph g(3);
  g.addEdge(0, 1, 4);

  DijkstraSolver solver(g);
  solver.run(0, 2);

  EXPECT_GE(solver.getDistanceTo(2), 1e9);
}

TEST(DijkstraTest, DifferentDParametersInHeap) {
  Graph g(5);
  g.addEdge(0, 1, 2);
  g.addEdge(1, 2, 3);
  g.addEdge(2, 3, 1);
  g.addEdge(3, 4, 4);

  DijkstraSolver solver(g);

  solver.run(0, 2);
  int res2 = solver.getDistanceTo(4);

  solver.run(0, 4);
  int res4 = solver.getDistanceTo(4);

  EXPECT_EQ(res2, res4);
  EXPECT_EQ(res4, 10);
}

TEST(DijkstraTest, StarGraphLayout) {
  Graph g(6);
  g.addEdge(0, 1, 5);
  g.addEdge(0, 2, 1);
  g.addEdge(0, 3, 10);
  g.addEdge(0, 4, 2);
  g.addEdge(0, 5, 7);

  DijkstraSolver solver(g);
  solver.run(0, 3);

  EXPECT_EQ(solver.getDistanceTo(2), 1);
  EXPECT_EQ(solver.getDistanceTo(3), 10);
  EXPECT_EQ(solver.getDistanceTo(4), 2);
}

TEST(DijkstraTest, InvalidTargetBounds) {
  Graph g(3);
  g.addEdge(0, 1, 2);

  DijkstraSolver solver(g);
  solver.run(0, 2);

  EXPECT_GE(solver.getDistanceTo(-1), 1e9);
  EXPECT_GE(solver.getDistanceTo(99), 1e9);
}

TEST(DijkstraTest, ZeroWeightEdges) {
  Graph g(3);
  g.addEdge(0, 1, 0);
  g.addEdge(1, 2, 0);

  DijkstraSolver solver(g);
  solver.run(0, 2);

  EXPECT_EQ(solver.getDistanceTo(2), 0);
}