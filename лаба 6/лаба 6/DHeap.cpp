#include "DHeap.h"
#include <algorithm>

DHeap::DHeap(int d, int maxVert) : d(d), capacity(maxVert), heapSize(0) {
	heap.reserve(capacity);
	pos.assign(capacity, -1);
}

bool DHeap::empty() const { return heapSize == 0; }
int DHeap::size() const { return heapSize; }

int DHeap::parent(int i) const { return(i - 1) / d; }
int DHeap::child(int i, int k) const { return i * d + k + 1; }

void DHeap::siftUp(int i) {
	while (i > 0) {
		int p = parent(i);
		if (heap[p].first > heap[i].first) {
			std::swap(heap[p], heap[i]);
			pos[heap[p].second] = p;
			pos[heap[i].second] = i;
			i = p;
		}
		else {
			break;
		}
	}
}

void DHeap::siftDown(int i) {
	int minInd = i;
	for (int k = 0; k < d; ++k) {
		int chId = child(i, k);
		if (chId < heapSize && heap[chId].first < heap[minInd].first)
			minInd = chId;
	}
	if (minInd != i) {
		std::swap(heap[i], heap[minInd]);
		pos[heap[i].second] = i;
		pos[heap[minInd].second] = minInd;
		siftDown(minInd);
	}
}

void DHeap::push(int vert, int dist) {
	if (heapSize >= capacity) return;
	heap.emplace_back(dist, vert);
	pos[vert] = heapSize;
	siftUp(heapSize);
	++heapSize;
}

std::pair<int, int> DHeap::pop() {
	if (heapSize == 0) return{ -1,-1 };
	std::pair<int, int> minEl = heap[0];
	pos[minEl.second] = -1;
	--heapSize;
	if (heapSize > 0) {
		heap[0] = heap[heapSize];
		pos[heap[0].second] = 0;
		heap.pop_back();
		siftDown(0);
	}
	else {
		heap.pop_back();
	}
	return minEl;
}

void DHeap::decrKey(int vert, int newDist) {
	int idx = pos[vert];
	if (idx == -1) {
		push(vert, newDist);
		return;
	}
	if (heap[idx].first <= newDist) return;
	heap[idx].first = newDist;
	siftUp(idx);
}

int DHeap::getDist(int vert) const {
	int idx = pos[vert];
	if (idx == -1) return -1;
	return heap[idx].first;
}