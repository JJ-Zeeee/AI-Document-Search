#include "HashTable.h"

// Makes all slots empty
HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++)
        table[i] = NULL;
    wordCount = 0;
}

// Deletes everything when the table is destroyed
HashTable::~HashTable() {
    clear();
}

// Turns a word into a slot number
int HashTable::hashFunction(const string& word) {
    int hash = 0;
    for (int i = 0; i < (int)word.length(); i++) {
        hash = (hash * 31 + (unsigned char)word[i]) % TABLE_SIZE;
    }
    return hash;
}

// Looks for a word in the chain of its slot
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

// Adds a word of a document, or increases its count
bool HashTable::insert(const string& word, int docId) {
    WordNode* node = findWord(word);

    // New word: add it to the start of the chain
    if (node == NULL) {
        int index = hashFunction(word);
        node = new WordNode(word);
        node->next = table[index];
        table[index] = node;
        wordCount++;
    }

    ListNode* entry = node->documents.search(docId);
    // This document already has the word
    if (entry != NULL) {
        entry->value++;
        return false;
    }
    node->documents.insertAtHead(docId, 1);
    return true;
}

// Returns the list of documents that have the word
LinkedList* HashTable::search(const string& word) {
    WordNode* node = findWord(word);
    if (node == NULL)
        return NULL;
    return &node->documents;
}

// Removes a document from the list of a word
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

    // No document has this word now, so delete it
    if (current->documents.isEmpty()) {
        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;
        delete current;
        wordCount--;
    }
}

// Deletes all words from all slots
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

// Counts the words that share a slot with another word
int HashTable::getCollisionCount() {
    int usedSlots = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL)
            usedSlots++;
    }
    return wordCount - usedSlots;
}
