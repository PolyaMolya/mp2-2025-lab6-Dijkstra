#include "DHeap.h"
#include <stdexcept>
#include <algorithm>

DHeap::DHeap(int dValue) {
	d = dValue;
}
int DHeap::parent(int index) const {
	return (index - 1) / d;
}
int DHeap::child(int index, int number) const {
	return d * index + number;
}
bool DHeap::empty() const {
	return heap.empty();
}
HeapNode DHeap::top() const {
	if (heap.empty()) {
		throw std::runtime_error("Heap is empty");
	}
	return heap[0];
}
void DHeap::shiftUp(int index) {
	while (index > 0) {
		int p = parent(index);
		if (heap[index].distance >= heap[p].distance) {
			break;
		}
		std::swap(heap[index], heap[p]);
		index = p;
	}
}
void DHeap::push(HeapNode node) {
	heap.push_back(node);
	shiftUp(heap.size() - 1);
}
void DHeap::shiftDown(int index) {
	while (true) {
		int smallest = index;
		for (int i = 1; i <= d; i++) {
			int childIndex = child(index, i);
			if (childIndex >= heap.size()) {
				continue;
			}
			if (heap[childIndex].distance < heap[smallest].distance) {
				smallest = childIndex;
			}
		}
		if (smallest == index) {
			break;
		}
		std::swap(heap[index], heap[smallest]);
		index = smallest;
	}
}
void DHeap::pop() {
	if (heap.empty()) {
		return;
	}
	heap[0] = heap.back();
	heap.pop_back();
	if (!heap.empty()) {
		shiftDown(0);
	}
}