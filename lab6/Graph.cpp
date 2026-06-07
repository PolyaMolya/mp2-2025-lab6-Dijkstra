#include "Graph.h"

Graph::Graph(int vertices) : num_vertex(vertices) { list.resize(vertices); }

void Graph::resize(int vertices) {
  num_vertex = vertices;
  list.assign(vertices, std::vector<Edge>());
}

void Graph::addEdge(int from, int to, double weight) {
  if (from >= 0 && from < num_vertex && to >= 0 && to < num_vertex) {
    list[from].push_back({to, weight});
    list[to].push_back({from, weight});
  }
}

void Graph::clear() {
  list.clear();
  num_vertex = 0;
}

int Graph::getVerticesCount() const { return num_vertex; }

const std::vector<std::vector<Edge>> &Graph::getAdjList() const { return list; }

void Graph::generateRandom(int edges_count, double min_w, double max_w) {
  int saved_vertices = num_vertex;

  if (saved_vertices <= 1)
    return;

  clear();

  num_vertex = saved_vertices;
  list.resize(num_vertex);

  for (int i = 1; i < num_vertex; ++i) {
    int parent =
        rand() % i;
    double weight = min_w + (double)(rand()) / RAND_MAX * (max_w - min_w);
    addEdge(parent, i, weight);
  }

  int remaining_edges = edges_count - (num_vertex - 1);
  int attempts = 0; // infinite loop protection
  while (remaining_edges > 0 && attempts < edges_count * 3) {
    attempts++;
    int u = rand() % num_vertex;
    int v = rand() % num_vertex;
    if (u == v)
      continue;

    bool exists = false;
    for (const auto &edge : list[u]) {
      if (edge.dest == v) {
        exists = true;
        break;
      }
    }
    if (exists)
      continue;

    double weight = min_w + (double)(rand()) / RAND_MAX * (max_w - min_w);
    addEdge(u, v, weight);
    remaining_edges--;
  }
}

bool Graph::isConnected() const {
  if (num_vertex == 0)
    return true;

  std::vector<bool> visited(num_vertex, false);
  std::queue<int> q;

  q.push(0);
  visited[0] = true;
  int visited_count = 1;

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (const auto &edge : list[u]) {
      if (!visited[edge.dest]) {
        visited[edge.dest] = true;
        visited_count++;
        q.push(edge.dest);
      }
    }
  }
  return visited_count == num_vertex;
}

bool Graph::hasNegativeWeights() const {
  for (int u = 0; u < num_vertex; ++u) {
    for (const auto &edge : list[u]) {
      if (edge.weight < 0)
        return true;
    }
  }
  return false;
}

void Graph::print() const {
  std::cout << "\nAdjacency list of a graph\n";
  for (int i = 0; i < num_vertex; ++i) {
    std::cout << "Vertex " << i << ": ";
    for (const auto &edge : list[i]) {
      std::cout << "-> " << edge.dest << " (w: " << edge.weight << ") ";
    }
    std::cout << "\n";
  }
}