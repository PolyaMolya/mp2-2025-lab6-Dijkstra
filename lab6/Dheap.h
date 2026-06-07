#pragma once

#include <algorithm>
#include <limits>
#include <vector>

class DHeap {
private:
  struct Node {
    int inx_vertex;
    double distance;
  };

  std::vector<Node> heap;
  std::vector<int> pos; // [i]=j, i - inx_vertex , j - position in tree 
  int d;

  void siftUp(int idx);
  void siftDown(int idx);

public:
  DHeap(int max_vertex, int d_val = 3);
  void insert(int ind, double distance);
  void decreaseKey(int ind, double new_dist);
  int extractMin();
  bool empty() const;
  bool contains(int ind) const;
  double getDistance(int ind) const;
};