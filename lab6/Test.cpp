#include "gtest/gtest.h"
#include "Graph.h" 
#include "DHeap.h"
#include "Dijkstra.h"

TEST(GraphTest, ConstructorSetsCorrectVertexCount) {
  Graph g(5);
  EXPECT_EQ(g.getVerticesCount(), 5);
}

TEST(GraphTest, ResizeChangesVertexCount) {
  Graph g;
  g.resize(7);
  EXPECT_EQ(g.getVerticesCount(), 7);
}

TEST(GraphTest, ClearResetsVertexCountToZero) {
  Graph g(4);
  g.clear();
  EXPECT_EQ(g.getVerticesCount(), 0);
}

TEST(GraphTest, AddEdgeIncreasesAdjListSize) {
  Graph g(2);
  g.addEdge(0, 1, 4.5);
  EXPECT_EQ(g.getAdjList()[0].size(), 1);
}

TEST(GraphTest, AddEdgeSetsCorrectDestination) {
  Graph g(2);
  g.addEdge(0, 1, 4.5);
  EXPECT_EQ(g.getAdjList()[0][0].dest, 1);
}

TEST(GraphTest, AddEdgeSetsCorrectWeight) {
  Graph g(2);
  g.addEdge(0, 1, 4.5);
  EXPECT_DOUBLE_EQ(g.getAdjList()[0][0].weight, 4.5);
}

TEST(GraphTest, SingleVertexIsConnected) {
  Graph g(1);
  EXPECT_TRUE(g.isConnected());
}

TEST(GraphTest, DisconnectedGraphReturnsFalse) {
  Graph g(3);
  EXPECT_FALSE(g.isConnected());
}

TEST(GraphTest, DetectsNegativeWeights) {
  Graph g(2);
  g.addEdge(0, 1, -2.5);
  EXPECT_TRUE(g.hasNegativeWeights());
}

TEST(GraphTest, NormalGraphHasNoNegativeWeights) {
  Graph g(2);
  g.addEdge(0, 1, 5.0);
  EXPECT_FALSE(g.hasNegativeWeights());
}

TEST(GraphTest, RandomGenKeepsVertexCount) {
  Graph g;
  g.resize(6);
  g.generateRandom(8, 1.0, 5.0);
  EXPECT_EQ(g.getVerticesCount(), 6);
}

TEST(GraphTest, RandomGenCreatesConnectedGraph) {
  Graph g;
  g.resize(4);
  g.generateRandom(5, 1.0, 5.0);
  EXPECT_TRUE(g.isConnected());
}

TEST(DHeapTest, NewHeapIsEmpty) {
  DHeap heap(5, 3);
  EXPECT_TRUE(heap.empty());
}

TEST(DHeapTest, HeapIsNotEmptyAfterInsert) {
  DHeap heap(5, 3);
  heap.insert(0, 10.0);
  EXPECT_FALSE(heap.empty());
}

TEST(DHeapTest, ExtractMinReturnsVertexWithLowestDistance) {
  DHeap heap(5, 3);
  heap.insert(0, 50.0);
  heap.insert(1, 10.0);
  heap.insert(2, 30.0);
  EXPECT_EQ(heap.extractMin(), 1);
}

TEST(DHeapTest, ContainsReturnsTrueForInsertedVertex) {
  DHeap heap(5, 3);
  heap.insert(2, 15.0);
  EXPECT_TRUE(heap.contains(2));
}

TEST(DHeapTest, GetDistanceReturnsCorrectValue) {
  DHeap heap(5, 3);
  heap.insert(0, 42.5);
  EXPECT_DOUBLE_EQ(heap.getDistance(0), 42.5);
}

TEST(DHeapTest, DecreaseKeyChangesMinElement) {
  DHeap heap(5, 3);
  heap.insert(0, 20.0);
  heap.insert(1, 30.0);
  heap.decreaseKey(1, 5.0);
  EXPECT_EQ(heap.extractMin(), 1);
}

TEST(DijkstraTest, IsCalculatedReturnsFalseBeforeRun) {
  Graph g(3);
  DijkstraSolver solver(g, 3);
  EXPECT_FALSE(solver.isCalculated());
}

TEST(DijkstraTest, RunReturnsTrueOnValidGraph) {
  Graph g(3);
  g.addEdge(0, 1, 2.0);
  g.addEdge(1, 2, 3.0);
  DijkstraSolver solver(g, 3);
  EXPECT_TRUE(solver.run(0));
}

TEST(DijkstraTest, IsCalculatedReturnsTrueAfterRun) {
  Graph g(3);
  g.addEdge(0, 1, 2.0);
  g.addEdge(1, 2, 3.0);
  DijkstraSolver solver(g, 3);
  solver.run(0);
  EXPECT_TRUE(solver.isCalculated());
}

TEST(DijkstraTest, StartVertexDistanceIsZero) {
  Graph g(3);
  g.addEdge(0, 1, 2.0);
  DijkstraSolver solver(g, 3);
  solver.run(0);
  EXPECT_DOUBLE_EQ(solver.getDistance(0), 0.0);
}

TEST(DijkstraTest, FindsOptimalShortestDistance) {
  Graph g(3);
  g.addEdge(0, 1, 2.0);
  g.addEdge(1, 2, 3.0);
  g.addEdge(0, 2, 10.0);
  DijkstraSolver solver(g, 3);
  solver.run(0);
  EXPECT_DOUBLE_EQ(solver.getDistance(2), 5.0);
}

TEST(DijkstraTest, ReturnsCorrectStartVertex) {
  Graph g(3);
  g.addEdge(0, 1, 2.0);
  DijkstraSolver solver(g, 3);
  solver.run(1);
  EXPECT_EQ(solver.getStartVertex(), 1);
}

TEST(DijkstraTest, ReturnsCorrectPathVector) {
  Graph g(3);
  g.addEdge(0, 1, 2.0);
  g.addEdge(1, 2, 3.0);
  g.addEdge(0, 2, 10.0);
  DijkstraSolver solver(g, 3);
  solver.run(0);

  std::vector<int> expected_path = {0, 1, 2};
  EXPECT_EQ(solver.getPath(2), expected_path);
}

TEST(DijkstraTest, RunReturnsFalseIfGraphHasNegativeWeights) {
  Graph g(3);
  g.addEdge(0, 1, -5.0);
  DijkstraSolver solver(g, 3);
  EXPECT_FALSE(solver.run(0));
}