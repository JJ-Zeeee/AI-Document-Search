#include "HashTable.h"

HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++)
        table[i] = NULL;
    wordCount = 0;
}

HashTable::~HashTable() {
    clear();
}

int HashTable::hashFunction(const string& word) {
    int hash = 0;
    for (int i = 0; i < (int)word.length(); i++) {
        hash = (hash * 31 + (unsigned char)word[i]) % TABLE_SIZE;
    }
    return hash;
}

WordNode* HashTable::findWord(const string& word) {
    int index = hashFunction(word);
    WordNode* current = table[index];
    while (current != NULL) {
        if (current->word == word)
            return current;
        current = current->next;
    }
    return NULL;
}

bool HashTable::insert(const string& word, int docId) {
    WordNode* node = findWord(word);

    if (node == NULL) {
        int index = hashFunction(word);
        node = new WordNode(word);
        node->next = table[index];
        table[index] = node;
        wordCount++;
    }

    ListNode* entry = node->documents.search(docId);
    if (entry != NULL) {
        entry->value++;
        return false;
    }
    node->documents.insertAtHead(docId, 1);
    return true;
}

LinkedList* HashTable::search(const string& word) {
    WordNode* node = findWord(word);
    if (node == NULL)
        return NULL;
    return &node->documents;
}

void HashTable::remove(const string& word, int docId) {
    int index = hashFunction(word);
    WordNode* current = table[index];
    WordNode* previous = NULL;

    while (current != NULL && current->word != word) {
        previous = current;
        current = current->next;
    }
    if (current == NULL)
        return;

    current->documents.remove(docId);

    if (current->documents.isEmpty()) {
        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;
        delete current;
        wordCount--;
    }
}

void HashTable::clear() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        while (table[i] != NULL) {
            WordNode* temp = table[i];
            table[i] = table[i]->next;
            delete temp;
        }
    }
    wordCount = 0;
}

int HashTable::getCollisionCount() {
    int usedSlots = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL)
            usedSlots++;
    }
    return wordCount - usedSlots;
}
