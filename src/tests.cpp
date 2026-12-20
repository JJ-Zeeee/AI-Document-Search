// TEST CASES. Run them with:  DSA_project.exe --test
#include "tests.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "../modules/BST.h"
#include "../modules/Graph.h"
#include "../modules/HashTable.h"
#include "../modules/LinkedList.h"
#include "../modules/MaxHeap.h"
#include "../modules/Queue.h"
#include "../modules/SearchEngine.h"
#include "../modules/TextUtils.h"
using namespace std;

static int passed = 0;
static int failed = 0;

// Prints PASS or FAIL for one test
static void check(const string& name, bool condition) {
    if (condition) {
        passed++;
        cout << "  [PASS] " << name << endl;
    }
    else {
        failed++;
        cout << "  [FAIL] " << name << endl;
    }
}

// Checks if two arrays are the same
static bool sameOrder(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i])
            return false;
    }
    return true;
}

// Tests the linked list
static void testLinkedList() {
    cout << "\nLinked List" << endl;
    LinkedList list;
    check("new list is empty", list.isEmpty());
    check("remove from empty list returns false", !list.remove(1));

    list.insertSorted(1, 5);
    list.insertSorted(2, 9);
    list.insertSorted(3, 1);
    list.insertSorted(4, 5);
    int order[4];
    int i = 0;
    for (ListNode* n = list.getHead(); n != NULL && i < 4; n = n->next)
        order[i++] = n->docId;
    int expected[] = { 2, 1, 4, 3 };
    check("insertSorted keeps the biggest value first", i == 4 && sameOrder(order, expected, 4));
    check("search finds a node", list.search(4) != NULL && list.search(4)->value == 5);
    check("search returns NULL if missing", list.search(99) == NULL);
    check("remove first, middle and last",
          list.remove(2) && list.remove(4) && list.remove(3) && list.getSize() == 1 && list.search(1) != NULL);
    list.insertAtHead(7, 0);
    check("insertAtHead", list.getHead()->docId == 7 && list.getSize() == 2);
}

// Tests the queue
static void testQueue() {
    cout << "\nQueue" << endl;
    Queue q;
    check("dequeue from empty queue returns -1", q.dequeue() == -1);
    q.enqueue(10);
    q.enqueue(20);
    int first = q.dequeue();
    int second = q.dequeue();
    check("first in, first out", first == 10 && second == 20 && q.isEmpty());
    q.enqueue(30);
    check("works again after becoming empty", q.dequeue() == 30);
}

// Tests the hash table
static void testHashTable() {
    cout << "\nHash Table" << endl;
    HashTable table;
    check("first insert returns true", table.insert("robot", 1));
    check("same word and document returns false", !table.insert("robot", 1));
    table.insert("robot", 2);
    check("word count goes up", table.search("robot")->search(1)->value == 2);
    check("word has two documents", table.search("robot")->getSize() == 2);
    check("unknown word returns NULL", table.search("banana") == NULL);

    table.remove("robot", 1);
    check("remove one document", table.search("robot")->getSize() == 1);
    table.remove("robot", 2);
    check("word disappears with its last document", table.search("robot") == NULL && table.getWordCount() == 0);

    // 2000 words in 1009 slots: collisions must happen
    for (int i = 0; i < 2000; i++)
        table.insert("word" + to_string(i), i % 100);
    bool allFound = true;
    for (int i = 0; i < 2000; i++) {
        LinkedList* list = table.search("word" + to_string(i));
        if (list == NULL || list->search(i % 100) == NULL)
            allFound = false;
    }
    check("chaining keeps all 2000 words (" + to_string(table.getCollisionCount()) + " collisions)",
          allFound && table.getCollisionCount() >= 2000 - TABLE_SIZE);

    for (int i = 0; i < 2000; i += 2)
        table.remove("word" + to_string(i), i % 100);
    bool correct = table.getWordCount() == 1000;
    for (int i = 0; i < 2000; i++) {
        bool found = table.search("word" + to_string(i)) != NULL;
        bool shouldBeFound = i % 2 == 1;
        if (found != shouldBeFound)
            correct = false;
    }
    check("removing half of the words keeps the other half", correct);
}

// Tests the binary search tree
static void testBST() {
    cout << "\nBinary Search Tree" << endl;
    BST tree;
    int result[20];
    check("empty tree", tree.getSorted(result, 20) == 0 && tree.search("x") == -1);

    string titles[] = { "m", "f", "t", "b", "h", "p", "w", "deep", "desk" };
    for (int i = 0; i < 9; i++)
        tree.insert(titles[i], i);

    int sorted[] = { 3, 7, 8, 1, 4, 0, 5, 2, 6 };
    check("inorder gives A-Z", tree.getSorted(result, 20) == 9 && sameOrder(result, sorted, 9));
    check("search", tree.search("p") == 5 && tree.search("z") == -1);
    int prefix[] = { 7, 8 };
    check("prefix search for \"de\"", tree.startsWith("de", result, 20) == 2 && sameOrder(result, prefix, 2));
    check("prefix with no match", tree.startsWith("zz", result, 20) == 0);

    TreePosition places[20];
    int placeCount = tree.getPositions(places, 20);
    check("positions: root m is on level 0 in column 5", placeCount == 9 && places[5].docId == 0
          && places[5].level == 0 && places[5].column == 5 && places[5].parentId == -1);
    check("positions: \"desk\" is below \"deep\"", places[2].docId == 8 && places[2].parentId == 7 && places[2].level == 4);
    int way[] = { 0, 2, 5 };
    check("search path to \"p\" is m, t, p", tree.getPath("p", result, 20) == 3 && sameOrder(result, way, 3));

    tree.remove("w");
    check("delete a leaf", tree.search("w") == -1 && tree.getSorted(result, 20) == 8);
    tree.remove("t");
    check("delete a node with one child", tree.search("t") == -1 && tree.search("p") == 5);
    tree.remove("m");
    int after[] = { 3, 7, 8, 1, 4, 5 };
    check("delete the root with two children", tree.getSorted(result, 20) == 6 && sameOrder(result, after, 6));
    tree.remove("not there");
    check("delete a missing title changes nothing", tree.getSorted(result, 20) == 6);

    BST skewed;
    for (int i = 0; i < 10; i++)
        skewed.insert(string(1, (char)('a' + i)), i);
    check("sorted input makes a skewed tree (height 9)", skewed.getHeight() == 9);
}

// Tests the max heap
static void testMaxHeap() {
    cout << "\nMax Heap" << endl;
    MaxHeap heap;
    HeapItem item;
    check("deleteRoot on empty heap returns false", !heap.deleteRoot(item));

    int scores[] = { 4, 15, 8, 23, 1, 15, 42 };
    for (int i = 0; i < 7; i++)
        heap.insert(i, scores[i]);
    bool parentsBigger = true;
    for (int i = 1; i < heap.getSize(); i++) {
        if (heap.getItem(i).score > heap.getItem((i - 1) / 2).score)
            parentsBigger = false;
    }
    check("no child is bigger than its parent", parentsBigger);
    int order[7];
    int count = 0;
    while (heap.deleteRoot(item))
        order[count++] = item.docId;
    int expected[] = { 6, 3, 1, 5, 2, 0, 4 };
    check("items come out from highest to lowest", count == 7 && sameOrder(order, expected, 7));

    for (int i = 0; i < HEAP_CAPACITY; i++)
        heap.insert(i, i);
    check("insert into a full heap returns false", !heap.insert(1, 1));
    check("biggest of 100 items is at the root", heap.deleteRoot(item) && item.score == 99);
}

// Tests the graph and BFS
static void testGraph() {
    cout << "\nGraph and BFS" << endl;
    Graph g;
    // Edges: 0-1, 0-2, 1-2, 1-3, 3-4  (0, 1 and 2 form a cycle)
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 9);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 4);
    g.addEdge(3, 4, 7);
    int result[10], level[10];

    int expected[] = { 2, 1, 3 };
    int count = g.BFS(0, 2, result, level, 10);
    check("BFS: strongest neighbour first, then level 2", count == 3 && sameOrder(result, expected, 3));
    check("BFS levels are correct", level[0] == 1 && level[1] == 1 && level[2] == 2);
    check("BFS stops at the maximum level", g.BFS(0, 1, result, level, 10) == 2);
    check("BFS respects the maximum results", g.BFS(0, 2, result, level, 1) == 1);
    check("edge is stored on both sides", g.getWeight(3, 4) == 7 && g.getWeight(4, 3) == 7);
    check("edge count", g.getEdgeCount() == 5);

    g.removeVertex(1);
    check("removeVertex removes its edges", g.getEdgeCount() == 2 && g.getWeight(0, 1) == 0 && g.getWeight(3, 1) == 0);
    check("isolated vertex has no results", g.BFS(50, 2, result, level, 10) == 0);
}

// Tests the cleaning of words
static void testText() {
    cout << "\nText cleaning" << endl;
    string word;
    int pos = 0;
    check("lowercase, no plural, no punctuation", nextWord("  The NETWORKS, and...", pos, word) && word == "network");
    pos = 0;
    check("stop words are skipped", !nextWord("the and of is", pos, word));
    pos = 0;
    check("empty text has no words", !nextWord("", pos, word));
}

// Tests the whole search engine
static void testSearchEngine(const string& dataFile) {
    cout << "\nSearch Engine" << endl;

    // Work on a copy, so the real data file is never changed by the tests
    string copyPath = dataFile + ".test";
    {
        ifstream source(dataFile, ios::binary);
        ofstream copy(copyPath, ios::binary);
        copy << source.rdbuf();
    }

    SearchEngine* engine = new SearchEngine();
    string message;
    SearchResult results[MAX_DOCUMENTS];
    int ids[MAX_DOCUMENTS];

    check("missing file returns false", !engine->loadFromFile("no_such_file.txt", message));
    bool loaded = engine->loadFromFile(copyPath, message);
    check("data file loads", loaded && engine->getDocumentCount() > 0);

    int before = engine->getDocumentCount();
    int wordsBefore = engine->getWordCount();
    int edgesBefore = engine->getEdgeCount();

    check("empty title is rejected", !engine->addDocument("  ", "AI", "text", message));
    check("add a document", engine->addDocument("Zebra Quantum Test", "AI",
          "zebraquantum zebraquantum neural network training data model layers", message));
    check("repeated title is rejected", !engine->addDocument("zebra QUANTUM test", "AI", "text", message));

    int count = engine->search("zebraquantum", results, MAX_DOCUMENTS);
    check("new document is found at once", count == 1 && results[0].score == 2);
    int id = results[0].docId;
    check("title suggestions", engine->getTitles("zebra", ids, MAX_DOCUMENTS) == 1 && ids[0] == id);
    count = engine->recommend(id, results, 5);
    check("recommendations leave out the document itself",
          count > 0 && results[0].docId != id && results[0].score >= MIN_SHARED_WORDS);

    count = engine->search("neural network", results, MAX_DOCUMENTS);
    bool ordered = count > 1;
    for (int i = 1; i < count; i++) {
        if (results[i].score > results[i - 1].score)
            ordered = false;
    }
    check("search results are sorted, best first", ordered);
    int single = engine->search("neural", results, MAX_DOCUMENTS);
    int singleScore = results[0].score;
    int twice = engine->search("neural NEURAL", results, MAX_DOCUMENTS);
    check("repeated query word is counted once", single == twice && singleScore == results[0].score);

    const string query = "neural network data";
    count = engine->search(query, results, MAX_DOCUMENTS);
    bool explained = count > 0;
    for (int i = 0; i < count; i++) {
        WordMatch matches[MAX_QUERY_WORDS];
        int matchCount = engine->explainScore(query, results[i].docId, matches, MAX_QUERY_WORDS);
        int sum = 0;
        for (int m = 0; m < matchCount; m++)
            sum += matches[m].count + (matches[m].inTitle ? TITLE_BONUS : 0);
        if (sum != results[i].score)
            explained = false;
    }
    check("the explanation adds up to the score of every result", explained);
    int wordsRead = 0;
    int slow = engine->countByReading(query, wordsRead);
    check("hash table and reading everything give the same count",
          slow > 0 && slow == engine->countWithHashTable(query) && wordsRead > slow);
    WordNode* chain = engine->getChain(engine->getSlot("network"));
    while (chain != NULL && chain->word != "network")
        chain = chain->next;
    check("a word is in the chain of its slot", chain != NULL);

    check("unknown word gives no results", engine->search("qwertyzxc", results, MAX_DOCUMENTS) == 0);
    check("empty query gives no results", engine->search("   ", results, MAX_DOCUMENTS) == 0);

    SearchEngine* second = new SearchEngine();
    second->loadFromFile(copyPath, message);
    check("saved to file and loaded again", second->getDocumentCount() == before + 1
          && second->getWordCount() == engine->getWordCount() && second->getEdgeCount() == engine->getEdgeCount());
    delete second;

    check("delete the document", engine->deleteDocument(id, message) && !engine->exists(id));
    check("deleted document cannot be found", engine->search("zebraquantum", results, MAX_DOCUMENTS) == 0);
    check("all structures are back to how they were", engine->getDocumentCount() == before
          && engine->getWordCount() == wordsBefore && engine->getEdgeCount() == edgesBefore);
    check("deleting twice returns false", !engine->deleteDocument(id, message));

    int fillers = MAX_DOCUMENTS - engine->getDocumentCount();
    for (int i = 0; i < fillers; i++)
        engine->addDocument("Filler " + to_string(i), "", "filler text", message);
    check("library limit of 100 is respected", engine->getDocumentCount() == MAX_DOCUMENTS
          && !engine->addDocument("One too many", "", "text", message));
    for (int i = 0; i < MAX_DOCUMENTS; i++)
        engine->deleteDocument(i, message);
    check("deleting everything empties all structures", engine->getDocumentCount() == 0
          && engine->getWordCount() == 0 && engine->getEdgeCount() == 0 && engine->getTreeHeight() == -1);

    delete engine;
    remove(copyPath.c_str());
}

// Runs all the tests and returns how many failed
int runTests(const string& dataFile) {
    passed = 0;
    failed = 0;
    testLinkedList();
    testQueue();
    testHashTable();
    testBST();
    testMaxHeap();
    testGraph();
    testText();
    testSearchEngine(dataFile);
    cout << "\nPassed: " << passed << "   Failed: " << failed << endl;
    return failed;
}
