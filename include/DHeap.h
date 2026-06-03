#pragma once
#include <vector>

struct HeapNode {
	int vertex;
	int distance;
};
class DHeap {
private:
	int d;
	std::vector<HeapNode> heap;
	int parent(int index) const;
	int child(int index, int number) const;
	void shiftUp(int index);
	void shiftDown(int index);
public:
	DHeap(int dValue = 2);
	bool empty() const;
	void push(HeapNode node);
	HeapNode top() const;
	void pop();
};
