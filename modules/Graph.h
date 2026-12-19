#pragma once
#include "LinkedList.h"

// WEIGHTED UNDIRECTED GRAPH (adjacency list)
// Vertex = a document
// Edge   = two documents that are similar
// Weight = how many different keywords they share

const int MAX_VERTICES = 100;

class Graph {
private:
    LinkedList adjacency[MAX_VERTICES];     // strongest neighbour first

public:
    void addEdge(int u, int v, int weight);     // O(degree)
    void removeVertex(int vertex);              // removes all edges of a document
    void clear();

    // Breadth First Search from "start", going at most maxLevel steps away.
    // Fills result[] with the visited documents and level[] with their distance.
    int BFS(int start, int maxLevel, int result[], int level[], int maxResults);    // O(V + E)

    ListNode* getNeighbours(int vertex) { return adjacency[vertex].getHead(); }
    int getWeight(int u, int v);                // 0 if there is no edge
    int getEdgeCount();
};
