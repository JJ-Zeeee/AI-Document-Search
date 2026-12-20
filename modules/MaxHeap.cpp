#include "MaxHeap.h"

// Starts with an empty heap
MaxHeap::MaxHeap() {
    size = 0;
}

// Higher score wins. If the scores are equal, the older document comes first.
bool MaxHeap::isBigger(const HeapItem& a, const HeapItem& b) {
    if (a.score != b.score)
        return a.score > b.score;
    return a.docId < b.docId;
}

// Swaps two items in the array
void MaxHeap::swapItems(int i, int j) {
    HeapItem temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Moves an item up while it is bigger than its parent
void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!isBigger(arr[index], arr[parent]))
            break;
        swapItems(index, parent);
        index = parent;
    }
}

// Moves an item down while a child is bigger
void MaxHeap::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < size && isBigger(arr[left], arr[largest]))
            largest = left;
        if (right < size && isBigger(arr[right], arr[largest]))
            largest = right;
        if (largest == index)
            break;

        swapItems(index, largest);
        index = largest;
    }
}

// Adds an item at the end and moves it up
bool MaxHeap::insert(int docId, int score) {
    if (size == HEAP_CAPACITY)
        return false;

    arr[size].docId = docId;
    arr[size].score = score;
    size++;
    heapifyUp(size - 1);
    return true;
}

// Takes out the root, which has the highest score
bool MaxHeap::deleteRoot(HeapItem& item) {
    if (size == 0)
        return false;

    item = arr[0];
    size--;
    if (size > 0) {
        arr[0] = arr[size];
        heapifyDown(0);
    }
    return true;
}
