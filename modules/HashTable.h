#pragma once
#include <string>
#include "LinkedList.h"
using namespace std;

// HASH TABLE with separate chaining
// Key   = a word
// Value = linked list of the documents that contain the word
// This is called an "inverted index" and it is how search engines find pages.

const int TABLE_SIZE = 1009;    // a prime number spreads the words better

class WordNode {
public:
    string word;
    LinkedList documents;       // docId + how many times the word appears
    WordNode* next;             // next word in the same slot (chaining)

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
    bool insert(const string& word, int docId);         // average O(1)
    LinkedList* search(const string& word);             // average O(1), NULL if not found
    void remove(const string& word, int docId);         // average O(1)
    void clear();

    // To draw the table
    int hashFunction(const string& word);               // slot of a word
    WordNode* getChain(int slot) { return table[slot]; }

    int getWordCount() { return wordCount; }
    int getCollisionCount();    // words that had to share a slot
};
