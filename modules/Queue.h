#pragma once
#include <cstddef>

// One node of the queue
class QueueNode {
public:
    int data;
    QueueNode* next;

    QueueNode(int value) {
        data = value;
        next = NULL;
    }
};

// Queue (first in, first out), used by BFS
class Queue {
private:
    QueueNode* front;
    QueueNode* rear;

    Queue(const Queue&);
    Queue& operator=(const Queue&);

public:
    Queue();
    ~Queue();

    void enqueue(int value);
    int dequeue();              // O(1), returns -1 if the queue is empty
    bool isEmpty() { return front == NULL; }
};
