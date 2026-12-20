#pragma once
#include <cstddef>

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

    void insertAtHead(int docId, int value);
    void insertSorted(int docId, int value);        // O(n), biggest value first
    ListNode* search(int docId);
    bool remove(int docId);
    void clear();

    ListNode* getHead() { return head; }
    int getSize() { return size; }
    bool isEmpty() { return head == NULL; }
};
