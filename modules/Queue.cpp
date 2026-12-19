#include "Queue.h"

Queue::Queue() {
    front = NULL;
    rear = NULL;
}

Queue::~Queue() {
    while (!isEmpty())
        dequeue();
}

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
