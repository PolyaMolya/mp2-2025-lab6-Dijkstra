#include "DHeap.h"

DHeap::DHeap(int max_vertex, int d_val) : d(d_val) {
  pos.assign(max_vertex, -1);
}

void DHeap::siftUp(int idx) {
  while (idx > 0) {
    int p = (idx - 1) / d; // parents index
    if (heap[idx].distance < heap[p].distance) {
      std::swap(pos[heap[idx].inx_vertex], pos[heap[p].inx_vertex]);
      std::swap(heap[idx], heap[p]);
      idx = p;
    } else {
      break;
    }
  }
}

void DHeap::siftDown(int idx) {
  int size = heap.size();
  while (true) {
    int best = idx;
    int first_child = d * idx + 1;

    for (int i = 0; i < d; ++i) {
      int child = first_child + i;
      if (child < size && heap[child].distance < heap[best].distance) {
        best = child;
      }
    }

    if (best != idx) {
      std::swap(pos[heap[idx].inx_vertex], pos[heap[best].inx_vertex]);
      std::swap(heap[idx], heap[best]);
      idx = best;
    } else {
      break;
    }
  }
}

void DHeap::insert(int vertex, double distance) {
  heap.push_back({vertex, distance});
  pos[vertex] = heap.size() - 1;
  siftUp(heap.size() - 1);
}

void DHeap::decreaseKey(int vertex, double new_dist) {
  int idx = pos[vertex];
  if (idx != -1 && new_dist < heap[idx].distance) {
    heap[idx].distance = new_dist;
    siftUp(idx);
  }
}

int DHeap::extractMin() {
  int min = heap[0].inx_vertex;
  pos[min] = -1;

  if (heap.size() > 1) {
    heap[0] = heap.back();
    pos[heap[0].inx_vertex] = 0;
    heap.pop_back();
    siftDown(0);
  } else {
    heap.pop_back();
  }
  return min;
}

bool DHeap::empty() const { return heap.empty(); }

bool DHeap::contains(int vertex) const {
  return vertex >= 0 && vertex < pos.size() && pos[vertex] != -1;
}

double DHeap::getDistance(int vertex) const {
  int idx = pos[vertex];
  return (idx != -1) ? heap[idx].distance
                     : std::numeric_limits<double>::infinity();
}