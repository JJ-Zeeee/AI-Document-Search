#pragma once
#include <cstddef>

// QUEUE made with a linked list (First In, First Out)
// Helper structure: BFS in the graph needs it.

class QueueNode {
public:
    int data;
    QueueNode* next;

    QueueNode(int value) {
        data = value;
        next = NULL;
    }
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;

    Queue(const Queue&);
    Queue& operator=(const Queue&);

public:
    Queue();
    ~Queue();

    void enqueue(int value);    // O(1)
    int dequeue();              // O(1), returns -1 if the queue is empty
    bool isEmpty() { return front == NULL; }
};
