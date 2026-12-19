#pragma once
#include <string>
#include "HashTable.h"
#include "BST.h"
#include "Graph.h"
#include "MaxHeap.h"
using namespace std;

// SEARCH ENGINE: connects all the data structures.
// The window (GUI) only talks to this class.

const int MAX_DOCUMENTS = 100;      // same as HEAP_CAPACITY and MAX_VERTICES
const int MIN_SHARED_WORDS = 4;     // shared keywords needed for a graph edge
const int TITLE_BONUS = 5;          // extra score when the word is in the title
const int MAX_QUERY_WORDS = 10;     // only the first 10 words of a search are used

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

// Why a document is in the results: one query word and what it added to the score
class WordMatch {
public:
    string word;
    int count;          // how many times it appears in the document
    bool inTitle;       // true = TITLE_BONUS was added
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
    bool isInTitle(const string& word, int docId);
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

    // Explaining a search
    int getQueryWords(const string& query, string words[], int maxWords);   // clean words, no repeats
    void fillHeap(const string& query, MaxHeap& heap);                      // all results, not taken out yet
    int explainScore(const string& query, int docId, WordMatch matches[], int maxMatches);

    // The same job done in two ways, to compare the speed.
    // Both return how many times the query words appear in all documents.
    int countWithHashTable(const string& query);
    int countByReading(const string& query, int& wordsRead);

    int getTitles(const string& prefix, int result[], int maxResults);      // A-Z
    bool exists(int docId);
    const Document& getDocument(int docId) { return documents[docId]; }

    // To draw the structures
    ListNode* getNeighbours(int docId) { return similarity.getNeighbours(docId); }
    int getTreePositions(TreePosition result[], int maxResults) { return titleTree.getPositions(result, maxResults); }
    int getTreePath(int docId, int path[], int maxResults);
    int getSlot(const string& word) { return wordIndex.hashFunction(word); }
    WordNode* getChain(int slot) { return wordIndex.getChain(slot); }

    int getDocumentCount() { return documentCount; }
    int getWordCount() { return wordIndex.getWordCount(); }
    int getCollisionCount() { return wordIndex.getCollisionCount(); }
    int getTreeHeight() { return titleTree.getHeight(); }
    int getEdgeCount() { return similarity.getEdgeCount(); }
};
