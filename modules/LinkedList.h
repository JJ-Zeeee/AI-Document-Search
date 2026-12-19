#pragma once
#include <cstddef>

// SINGLY LINKED LIST (the linear structure of the project)
// Every node stores a document id and a number that belongs to it.
// It is used in two places:
//   1. Hash table : value = how many times the word appears in the document
//   2. Graph      : value = how many keywords two documents share (edge weight)

class ListNode {
public:
    int docId;
    int value;
    ListNode* next;

    ListNode(int id, int v) {
        docId = id;
        value = v;
        next = NULL;
    }
};

class LinkedList {
private:
    ListNode* head;
    int size;

    // A list owns its nodes, so copying is switched off to avoid deleting them twice
    LinkedList(const LinkedList&);
    LinkedList& operator=(const LinkedList&);

public:
    LinkedList();
    ~LinkedList();

    void insertAtHead(int docId, int value);        // O(1)
    void insertSorted(int docId, int value);        // O(n), biggest value first
    ListNode* search(int docId);                    // O(n)
    bool remove(int docId);                         // O(n)
    void clear();                                   // O(n)

    ListNode* getHead() { return head; }
    int getSize() { return size; }
    bool isEmpty() { return head == NULL; }
};
