#pragma once
#include <string>
#include "HashTable.h"
#include "BST.h"
#include "Graph.h"
#include "MaxHeap.h"
using namespace std;

const int MAX_DOCUMENTS = 100;      // same as HEAP_CAPACITY and MAX_VERTICES
const int MIN_SHARED_WORDS = 4;     // shared keywords needed for a graph edge
const int TITLE_BONUS = 5;          // extra score when the word is in the title
const int MAX_QUERY_WORDS = 10;

// One document
class Document {
public:
    string title;
    string topic;
    string content;
    bool used;

    Document() { used = false; }
};

// One result of a search or a recommendation
class SearchResult {
public:
    int docId;
    int score;          // search: relevance, recommendation: shared keywords
    int level;          // recommendation only: 1 = direct, 2 = friend of a friend
};

// A search word and how many times it was found
class WordMatch {
public:
    string word;
    int count;
    bool inTitle;
};

// Connects all the data structures. The window only uses this class.
class SearchEngine {
private:
    Document documents[MAX_DOCUMENTS];
    int documentCount;
    string filePath;

    HashTable wordIndex;
    BST titleTree;
    Graph similarity;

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

    int search(const string& query, SearchResult results[], int maxResults);
    int recommend(int docId, SearchResult results[], int maxResults);

    int getQueryWords(const string& query, string words[], int maxWords);
    void fillHeap(const string& query, MaxHeap& heap);
    int explainScore(const string& query, int docId, WordMatch matches[], int maxMatches);

    int countWithHashTable(const string& query);
    int countByReading(const string& query, int& wordsRead);

    int getTitles(const string& prefix, int result[], int maxResults);
    bool exists(int docId);
    const Document& getDocument(int docId) { return documents[docId]; }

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
