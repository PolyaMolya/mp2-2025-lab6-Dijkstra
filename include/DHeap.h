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
    std::vector<Node> data;
    int d_ary;

    void siftUp(int index) {
        while (index > 0) {
            int p = (index - 1) / d_ary;
            if (data[index].priority < data[p].priority) {
                std::swap(data[index], data[p]);
                index = p;
            } else {
                break;
            }
        }
    }

    void siftDown(int index) {
        int sz = data.size();
        while (true) {
            int minC = -1;
            int firstC = d_ary * index + 1;

            for (int i = 0; i < d_ary; ++i) {
                int c = firstC + i;
                if (c < sz) {
                    if (minC == -1 || data[c].priority < data[minC].priority) {
                        minC = c;
                    }
                } else {
                    break;
                }
            }

            if (minC != -1 && data[minC].priority < data[index].priority) {
                std::swap(data[index], data[minC]);
                index = minC;
            } else {
                break;
            }
        }
    }

public:
    DHeap(int d = 2) : d_ary(d) {
        if (d_ary < 2) throw std::invalid_argument("d must be >= 2");
    }

    bool empty() const { return data.empty(); }

    void insert(T val, Priority p) {
        data.push_back({val, p});
        siftUp(data.size() - 1);
    }

    Node extractMin() {
        if (empty()) throw std::runtime_error("Heap is empty");
        Node res = data.front();
        data.front() = data.back();
        data.pop_back();
        if (!empty()) {
            siftDown(0);
        }
        return res;
    }
};