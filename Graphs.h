#include <iostream>
#include <functional>
#include <memory>
#include <vector>
#include <optional>


struct Node {
    size_t verh;
    size_t weight;
    struct Node* next;
    Node(size_t v, size_t w = 0) : verh(v), weight(w), next(nullptr) {}
};

class Binary_Heap {
    std::vector<Node> heap;


    void up(int i) {
        while (i != 0 && heap[i].weight < heap[(i - 1) / 2].weight) {
            std::swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void down(int i) {
        while (2 * i + 1 < heap.size()) {
            int maxChild = 2 * i + 1;
            if (maxChild + 1 < heap.size() && heap[maxChild].weight > heap[maxChild + 1].weight) maxChild++;
            if (heap[i].weight <= heap[maxChild].weight) break;

            std::swap(heap[i], heap[maxChild]);
            i = maxChild;
        }
    }
public:
    Binary_Heap(){}
    Binary_Heap(std::vector<Node>& nodes) {
        heap = nodes;
        for (int i = heap.size(); i >= 0; i--) {
            down(i);
        }
    }
    void push(Node node) {
        heap.push_back(node);
        up(heap.size() - 1);
    }
    Node pop() {
        Node node = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        if (!heap.empty()) down(0);
        return node;
    }
    bool empty() const {
        return heap.empty();
    }
    void print() {
        for (int i = 0; i < size(heap); i++) {
            std::cout << heap[i].weight << " ";
        }
    }
};





class Graph {
private:
	Node** node_list;
	size_t size;
	size_t capacity;
public:
    Graph(){}
	Graph(size_t _size) {
		size = _size;
		node_list = new Node * [size];

		for (int i = 0; i < size; i++) node_list[i] = nullptr;

	}
    ~Graph() {
        for (size_t i = 0; i < size; i++) {
            Node* current = node_list[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
        delete[] node_list;
    }
    void clear() {
        for (size_t i = 0; i < size; i++) {
            Node* current = node_list[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
        delete[] node_list;
    }
    size_t getSize() {
        return size;
    }
    Graph& operator=(Graph&& other) {
        if (this != &other) {
            clear();   
            size = other.size;
            node_list = other.node_list;
            other.node_list = nullptr;
            other.size = 0;
        }
        return *this;
    }

	void add_veth(size_t from, size_t to, size_t weight = 0) {
		Node* new_node = new Node(to, weight);
		new_node->next = node_list[from];
		node_list[from] = new_node;
	}
    
    void dfs(size_t v, std::vector<bool>& visited) const {
        visited[v] = true;
        Node* curr = node_list[v];
        while (curr) {
            if (!visited[curr->verh]) {
                dfs(curr->verh, visited);
            }
            curr = curr->next;
        }
    }

    void  djeykstra(size_t start, std::vector<size_t>& dist, std::vector<int>& prev) const {
        double INF = INFINITY;
        dist.assign(size, INF);
        prev.assign(size, -1);  
        dist[start] = 0;

        Binary_Heap heap;
        heap.push(Node(start, 0));

        while (!heap.empty()) {
            Node cur = heap.pop();
            size_t u = cur.verh;
            size_t d = cur.weight;
            if (d > dist[u]) continue;

            Node* edge = node_list[u];
            while (edge) {
                size_t v = edge->verh;
                size_t w = edge->weight;
                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;  
                    heap.push(Node(v, dist[v]));
                }
                edge = edge->next;
            }
        }
    }
    bool conditions() {
        std::vector<std::vector<size_t>> undir_adj(size);
        for (size_t from = 0; from < size; ++from) {
            Node* edge = node_list[from];
            while (edge != nullptr) {
                size_t to = edge->verh;
                undir_adj[from].push_back(to);
                undir_adj[to].push_back(from);
                edge = edge->next;
            }
        }

        std::vector<bool> mark(size, false);

        std::function<void(size_t)> dfs_undir = [&](size_t curr) {
            mark[curr] = true;
            for (size_t sosed : undir_adj[curr]) {
                if (!mark[sosed]) {
                    dfs_undir(sosed);
                }
            }
            };

        if (size > 0) dfs_undir(0);

        for (size_t idx = 0; idx < size; ++idx) {
            if (!mark[idx]) return false;
        }
        return true;
    }
    void print() const {
        std::cout << "Graph with " << size << " verh:" << std::endl;
        for (size_t i = 0; i < size; i++) {
            std::cout << "Verh " << i << ": ";

            Node* current = node_list[i];
            if (current == nullptr) {
                std::cout << " ";
            }

            while (current != nullptr) {
                std::cout << "-> " << current->verh;
                if (current->weight != 0) {
                    std::cout << "(weight:" << current->weight << ")";
                }
                std::cout << " ";
                current = current->next;
            }
            std::cout << std::endl;
        }
    }
};