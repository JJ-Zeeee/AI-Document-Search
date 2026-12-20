#pragma once

// MAX HEAP of search results, stored in an array
// parent = (i - 1) / 2,  left child = 2i + 1,  right child = 2i + 2

const int HEAP_CAPACITY = 100;

// A document and its score
class HeapItem {
public:
    int docId;
    int score;
};

class MaxHeap {
private:
    HeapItem arr[HEAP_CAPACITY];
    int size;

    bool isBigger(const HeapItem& a, const HeapItem& b);
    void swapItems(int i, int j);
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxHeap();

    bool insert(int docId, int score);
    bool deleteRoot(HeapItem& item);
    bool isEmpty() { return size == 0; }
    int getSize() { return size; }
    HeapItem getItem(int index) { return arr[index]; }
};
