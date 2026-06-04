#include "gtest/gtest.h"
#include "Graph.h"
#include "DHeap.h"
#include "Dijkstra.h"

TEST(test_GraphDijkstra, test_vertex_count) {
	Graph graph(5);
	EXPECT_EQ(graph.getVerticesCount(), 5);
}
TEST(test_GraphDijkstra, test_has_negative_weights) {
    Graph graph(3);
    graph.addEdge(0, 1, -5);
    EXPECT_TRUE(graph.hasNegativeWeights());
}
TEST(test_GraphDijkstra, test_is_connected_graph) {
    Graph graph(4);
    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 1);
    graph.addEdge(2, 3, 1);
    EXPECT_TRUE(graph.isConnected());
}
TEST(test_GraphDijkstra, test_is_not_connected_graph) {
    Graph graph(4);
    graph.addEdge(0, 1, 1);
    EXPECT_FALSE(graph.isConnected());  
}
TEST(test_GraphDijkstra, test_minimum_element) {
    DHeap heap(4);
    heap.push({ 0, 15 });
    heap.push({ 1, 5 });
    heap.push({ 2, 20 });
    heap.push({ 3, 1 });
    EXPECT_EQ(heap.top().distance, 1);
}
TEST(test_GraphDijkstra, test_pop_order) {
    DHeap heap(4);
    heap.push({ 0, 10 });
    heap.push({ 1, 3 });
    heap.push({ 2, 7 });
    EXPECT_EQ(heap.top().distance, 3);
    heap.pop();
    EXPECT_EQ(heap.top().distance, 7);
    heap.pop();
    EXPECT_EQ(heap.top().distance,10);
}
TEST(test_GraphDijkstra, test_dijkstra_distances) {
    Graph graph(4);
    graph.addEdge(0, 1, 1);
    graph.addEdge(0, 2, 4);
    graph.addEdge(1, 2, 2);
    graph.addEdge(2, 3, 1);
    Dijkstra dijkstra;
    dijkstra.run(graph, 0);
    EXPECT_EQ(dijkstra.getDistance(0), 0);
    EXPECT_EQ(dijkstra.getDistance(1), 1);
    EXPECT_EQ(dijkstra.getDistance(2), 3);
    EXPECT_EQ(dijkstra.getDistance(3), 4);
}
TEST(test_GraphDijkstra, test_path_recovery) {
    Graph graph(4);
    graph.addEdge(0, 1, 1);
    graph.addEdge(0, 2, 4);
    graph.addEdge(1, 2, 2);
    graph.addEdge(2, 3, 1);
    Dijkstra dijkstra;
    dijkstra.run(graph, 0);
    std::vector<int> path = dijkstra.getPath(3);
    std::vector<int> expected = { 0, 1, 2, 3 };
    EXPECT_EQ(path, expected);
}
TEST(test_GraphDijkstra, test_single_vertex_graph) {
    Graph graph(1);
    EXPECT_TRUE(graph.isConnected());
    EXPECT_EQ(graph.getVerticesCount(), 1);
}
TEST(test_GraphDijkstra, test_cost_direct_edge_is_shortest) {
    Graph graph(3);
    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 2, 1);
    graph.addEdge(2, 1, 10);
    Dijkstra dijkstra;
    dijkstra.run(graph, 0);
    EXPECT_EQ(dijkstra.getDistance(1), 5);
}
TEST(test_GraphDijkstra, test_direct_edge_is_shortest) {
    Graph graph(3);
    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 2, 1);
    graph.addEdge(2, 1, 10);
    Dijkstra dijkstra;
    dijkstra.run(graph, 0);
    std::vector<int> expected = { 0, 1 };
    EXPECT_EQ(dijkstra.getPath(1), expected);
}
TEST(test_GraphDijkstra, test_indirect_path_is_better) {
    Graph graph(3);
    graph.addEdge(0, 1, 10);
    graph.addEdge(0, 2, 2);
    graph.addEdge(2, 1, 3);
    Dijkstra dijkstra;
    dijkstra.run(graph, 0);
    EXPECT_EQ(dijkstra.getDistance(1), 5);
    std::vector<int> expected = { 0, 2, 1 };
    EXPECT_EQ(dijkstra.getPath(1),expected);
}
TEST(test_GraphDijkstra, test_large_number_of_elements) {
    DHeap heap(4);
    for (int i = 100; i >= 1; --i) {
        heap.push({ i, i });
    }
    EXPECT_EQ(heap.top().distance, 1);
}
