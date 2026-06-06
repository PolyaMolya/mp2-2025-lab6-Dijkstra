#pragma once

#include <vector>
#include <utility>

class DHeap{
private:
	int d;
	int capacity;
	int heapSize;
	std::vector<std::pair<int, int>> heap;
	std::vector<int> pos;
	int parent(int i) const;
	int child(int i, int k) const;
	void siftUp(int i);
	void siftDown(int i);
public:
	DHeap(int d, int maxVert);
	bool empty() const;
	int size() const;
	void push(int vert, int dist);
	std::pair<int, int> pop();
	void decrKey(int vert, int newDist);
	int getDist(int vert) const;
};