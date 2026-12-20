#pragma once
#include <string>
#include "LinkedList.h"
using namespace std;

// HASH TABLE with separate chaining
// Key   = a word
// Value = linked list of the documents that contain the word

const int TABLE_SIZE = 1009;    // a prime number spreads the words better

// One word and the documents that have it
class WordNode {
public:
    string word;
    LinkedList documents;
    WordNode* next;

    WordNode(string w) {
        word = w;
        next = NULL;
    }
};

class HashTable {
private:
    WordNode* table[TABLE_SIZE];
    int wordCount;

    WordNode* findWord(const string& word);

    HashTable(const HashTable&);
    HashTable& operator=(const HashTable&);

public:
    HashTable();
    ~HashTable();

    // Returns true if this is the first time the word is seen in this document
    bool insert(const string& word, int docId);
    LinkedList* search(const string& word);
    void remove(const string& word, int docId);
    void clear();

    int hashFunction(const string& word);
    WordNode* getChain(int slot) { return table[slot]; }

    int getWordCount() { return wordCount; }
    int getCollisionCount();
};
