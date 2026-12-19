#pragma once
#include <string>
#include "HashTable.h"
#include "BST.h"
#include "Graph.h"
using namespace std;

// SEARCH ENGINE: connects all the data structures.
// The window (GUI) only talks to this class.

const int MAX_DOCUMENTS = 100;      // same as HEAP_CAPACITY and MAX_VERTICES
const int MIN_SHARED_WORDS = 4;     // shared keywords needed for a graph edge
const int TITLE_BONUS = 5;          // extra score when the word is in the title

class Document {
public:
    string title;
    string topic;
    string content;
    bool used;          // false = empty slot

    Document() { used = false; }
};

class SearchResult {
public:
    int docId;
    int score;          // search: relevance, recommendation: shared keywords
    int level;          // recommendation only: 1 = direct, 2 = friend of a friend
};

class SearchEngine {
private:
    Document documents[MAX_DOCUMENTS];      // docId is the index in this array
    int documentCount;
    string filePath;

    HashTable wordIndex;        // word -> documents that contain it
    BST titleTree;              // titles in alphabetical order
    Graph similarity;           // which documents are similar

    int findFreeSlot();
    void storeDocument(int docId, const string& title, const string& topic, const string& content);
    void indexDocument(int docId);
    bool saveToFile();
    void clearAll();

public:
    SearchEngine();

    bool loadFromFile(const string& path, string& message);
    bool addDocument(string title, string topic, string content, string& message);
    bool deleteDocument(int docId, string& message);

    // Both fill results[] and return how many were found
    int search(const string& query, SearchResult results[], int maxResults);
    int recommend(int docId, SearchResult results[], int maxResults);

    int getTitles(const string& prefix, int result[], int maxResults);      // A-Z
    bool exists(int docId);
    const Document& getDocument(int docId) { return documents[docId]; }

    int getDocumentCount() { return documentCount; }
    int getWordCount() { return wordIndex.getWordCount(); }
    int getCollisionCount() { return wordIndex.getCollisionCount(); }
    int getTreeHeight() { return titleTree.getHeight(); }
    int getEdgeCount() { return similarity.getEdgeCount(); }
};
