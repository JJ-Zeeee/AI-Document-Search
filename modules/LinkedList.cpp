#include "LinkedList.h"

LinkedList::LinkedList() {
    head = NULL;
    size = 0;
}

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::insertAtHead(int docId, int value) {
    ListNode* newNode = new ListNode(docId, value);
    newNode->next = head;
    head = newNode;
    size++;
}

// Same idea as the priority queue made with a linked list:
// walk forward until the correct position is found, then link the node.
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

ListNode* LinkedList::search(int docId) {
    ListNode* current = head;
    while (current != NULL) {
        if (current->docId == docId)
            return current;
        current = current->next;
    }
    return NULL;
}

bool LinkedList::remove(int docId) {
    ListNode* current = head;
    ListNode* previous = NULL;

    while (current != NULL && current->docId != docId) {
        previous = current;
        current = current->next;
    }
    if (current == NULL)
        return false;               // not in the list

    if (previous == NULL)
        head = current->next;       // removing the first node
    else
        previous->next = current->next;

    delete current;
    size--;
    return true;
}

void LinkedList::clear() {
    while (head != NULL) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    size = 0;
}
