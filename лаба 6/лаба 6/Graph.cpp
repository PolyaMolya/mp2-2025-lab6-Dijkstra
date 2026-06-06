#include "Graph.h"
#include "DHeap.h"
#include "utils.h"
#include <sstream>
#include<string>
#include <iostream>
#include <queue>
#include <algorithm>
#include <climits>
#include <random>
#include <chrono>

using namespace std;

Graph::Graph(int vert): n(vert), adj(vert) {}

void Graph::addEdge(int u, int v, int weight) {
	if (u < 0 || u >= n || v < 0 || v >= n) return;
	adj[u].push_back({ v,weight });
	adj[v].push_back({ u,weight });
}

void Graph::readMan() {
	int m = safeInputInt("Введите количество рёбер: ", 0, INT_MAX);
	cout << "Вводите рёбра в формате: u v weight (0 <= u,v < " << n << ", weight >= 0)\n";
	for (int i = 0; i < m; ++i) {
		while (true) {
			cout << "Ребро " << i + 1 << ": ";
			string line;
			getline(cin, line);
			if (line.empty()) {
				continue;
			}
			istringstream iss(line);
			int u, v, w;
			if (iss >> u >> v >> w) {
				char leftover;
				if (iss >> leftover) {
					cout << "Ошибка: в строке лишние символы. Повторите ввод.\n";
					continue;
				}
				if (u < 0 || u >= n || v < 0 || v >= n) {
					cout << "Ошибка: вершины должны быть от 0 до " << n - 1 << ". Повторите.\n";
					continue;
				}
				if (w < 0) {
					cout << "Ошибка: вес не может быть отрицательным. Повторите.\n";
					continue;
				}
				addEdge(u, v, w);
				break;
			}
			else {
				cout << "Ошибка: не удалось прочитать три целых числа. Повторите ввод.\n";
			}
		}
	}
}

void Graph::generRand(int edgeCount, int maxWeight) {
	adj.assign(n, vector<Edge>());
	if (edgeCount < n - 1) {
		cout << "edge malo, up do " << n - 1 << "\n";
		edgeCount = n - 1;
	}
	unsigned seed = chrono::system_clock::now().time_since_epoch().count();
	default_random_engine rng(seed);
	uniform_int_distribution<int> weightDist(1, maxWeight);
	uniform_int_distribution<int> vertDist(0, n - 1);
	vector<int> used(n, 0);
	vector<int> vert;
	used[0] = 1;
	vert.push_back(0);
	
	for (int i = 1; i < n; ++i) {
		uniform_int_distribution<int> idxDist(0, vert.size() - 1);
		int u = vert[idxDist(rng)];
		int v = i;
		int w = weightDist(rng);
		addEdge(u, v, w);
		used[v] = 1;
		vert.push_back(v);
	}

	int added = n - 1;
	while (added < edgeCount) {
		int u = vertDist(rng);
		int v = vertDist(rng);
		if (u == v) continue;

		bool exists = false;
		for (const auto& e : adj[u]) {
			if (e.to == v) { exists = true; break; }
		}
		if (exists) continue;

		int w = weightDist(rng);
		addEdge(u, v, w);
		++added;
	}
}

bool Graph::isConnec() const {
	if (n == 0) return true;
	vector<bool> visited(n, false);
	queue<int> q;
	q.push(0);
	visited[0] = true;
	int count = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (const auto& e : adj[u]) {
			if (!visited[e.to]) {
				visited[e.to] = true;
				++count;
				q.push(e.to);
			}
		}
	}
	return count == n;
}

bool Graph::nonnegativeWeight() const {
	for (int u = 0; u < n; ++u) {
		for (const auto& e : adj[u]) {
			if (e.weight < 0) return false;
		}
	}
	return true;
}

void Graph::printGraph() const {
	cout << "graf(list smejnosti):\n";
	for (int u = 0; u < n; ++u) {
		cout << u << ": ";
		for (const auto& e : adj[u]) {
			cout << "(" << e.to << ", " << e.weight << ") ";
		}
		cout << "\n";
	}
}

pair<vector<int>, vector<int>> Graph::dijkstra(int start) const {
	const int INF = INT_MAX;
	vector<int> dist(n, INF);
	vector<int> prev(n, -1);
	if (start < 0 || start >= n) return{ dist, prev };
	dist[start] = 0;
	DHeap heap(4, n);
	heap.push(start, 0);
	while (!heap.empty()) {
		std::pair<int, int> top = heap.pop();;
		int d_u = top.first;
		int u = top.second;
		if (d_u != dist[u]) continue;
		for (const auto& edge : adj[u]) {
			int v = edge.to;
			int w = edge.weight;
			if (dist[u] != INF && dist[u] + w < dist[v]) {
				dist[v] = dist[u] + w;
				prev[v] = u;
				heap.decrKey(v, dist[v]);
			}
		}
	}
	return { dist,prev };
}

void Graph::printShortPath(int start, int target, const vector<int>& dist, const vector<int>& prev) const {
	if (target < 0 || target >= n) {
		cout << "incorrect target vert.\n";
		return;
	}
	if (dist[target] == INT_MAX) {
		cout << "pyt is " << start << " v " << target << " ne syshestvyet.\n";
		return;
	}
	vector<int> path;
	for (int v = target; v != -1; v=prev[v]) {
		path.push_back(v);
	}
	reverse(path.begin(), path.end());
	cout << "korotki pyt is " << start << " v " << target << ":\n";
	for (size_t i = 0; i < path.size(); ++i) {
		cout << path[i];
		if (i != path.size() - 1) cout << " -> ";
	}
	cout << "\nstoimost pyti: " << dist[target] << "\n";
}

int Graph::getVertCount() const {
	return n;
}