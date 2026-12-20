#include "LinkedList.h"

// Starts with an empty list
LinkedList::LinkedList() {
    head = NULL;
    size = 0;
}

// Deletes all nodes when the list is destroyed
LinkedList::~LinkedList() {
    clear();
}

// Adds a new node at the start of the list
void LinkedList::insertAtHead(int docId, int value) {
    ListNode* newNode = new ListNode(docId, value);
    newNode->next = head;
    head = newNode;
    size++;
}

// Adds a node in order, biggest value first
void LinkedList::insertSorted(int docId, int value) {
    ListNode* newNode = new ListNode(docId, value);
    size++;

    if (head == NULL || value > head->value) {
        newNode->next = head;
        head = newNode;
        return;
    }

    ListNode* current = head;
    while (current->next != NULL && current->next->value >= value) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
}

// Finds the node of a document, NULL if not found
ListNode* LinkedList::search(int docId) {
    ListNode* current = head;
    while (current != NULL) {
        if (current->docId == docId)
            return current;
        current = current->next;
    }
    return NULL;
}

// Removes the node of a document
bool LinkedList::remove(int docId) {
    ListNode* current = head;
    ListNode* previous = NULL;

    while (current != NULL && current->docId != docId) {
        previous = current;
        current = current->next;
    }
    if (current == NULL)
        return false;

    if (previous == NULL)
        head = current->next;
    else
        previous->next = current->next;

    delete current;
    size--;
    return true;
}

// Deletes every node
void LinkedList::clear() {
    while (head != NULL) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    size = 0;
}
