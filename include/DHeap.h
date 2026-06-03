#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>

template <typename T, typename Priority>
class DHeap {
 public:
  struct Node {
    T value;
    Priority priority;
  };

 private:
  std::vector<Node> heap;
  int d;

  void heapifyUp(int index) {
    while (index > 0) {
      int parent = (index - 1) / d;
      if (heap[index].priority < heap[parent].priority) {
        std::swap(heap[index], heap[parent]);
        index = parent;
      } else {
        break;
      }
    }
  }

  void heapifyDown(int index) {
    int size = heap.size();
    while (true) {
      int bestChild = -1;
      int firstChild = d * index + 1;

      for (int i = 0; i < d; ++i) {
        int child = firstChild + i;
        if (child < size) {
          if (bestChild == -1 ||
              heap[child].priority < heap[bestChild].priority) {
            bestChild = child;
          }
        } else {
          break;
        }
      }

      if (bestChild != -1 && heap[bestChild].priority < heap[index].priority) {
        std::swap(heap[index], heap[bestChild]);
        index = bestChild;
      } else {
        break;
      }
    }
  }

 public:
  DHeap(int d_val = 2) : d(d_val) {
    if (d < 2) throw std::invalid_argument("The parameter d have to be >= 2");
  }

  bool empty() const { return heap.empty(); }

  void insert(T value, Priority priority) {
    heap.push_back({value, priority});
    heapifyUp(heap.size() - 1);
  }

  Node extractMin() {
    if (empty()) throw std::runtime_error("The pile is empty");
    Node minNode = heap.front();
    heap.front() = heap.back();
    heap.pop_back();
    if (!empty()) {
      heapifyDown(0);
    }
    return minNode;
  }
};