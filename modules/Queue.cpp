#include "Queue.h"

// Starts with an empty queue
Queue::Queue() {
    front = NULL;
    rear = NULL;
}

// Removes all nodes when the queue is destroyed
Queue::~Queue() {
    while (!isEmpty())
        dequeue();
}

// Adds a value at the rear
void Queue::enqueue(int value) {
    QueueNode* newNode = new QueueNode(value);
    if (rear == NULL) {
        front = newNode;
        rear = newNode;
        return;
    }
    rear->next = newNode;
    rear = newNode;
}

// Removes and returns the front value, -1 if empty
int Queue::dequeue() {
    if (front == NULL)
        return -1;

    QueueNode* temp = front;
    int value = temp->data;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    delete temp;
    return value;
}
