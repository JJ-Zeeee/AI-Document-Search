#pragma once
#include "LinkedList.h"

// WEIGHTED UNDIRECTED GRAPH (adjacency list)
// Weight = how many different keywords they share

const int MAX_VERTICES = 100;

class Graph {
private:
    LinkedList adjacency[MAX_VERTICES];

public:
    void addEdge(int u, int v, int weight);
    void removeVertex(int vertex);
    void clear();

    // Breadth First Search from "start", going at most maxLevel steps away.
    // Fills result[] with the visited documents and level[] with their distance.
    int BFS(int start, int maxLevel, int result[], int level[], int maxResults);

    ListNode* getNeighbours(int vertex) { return adjacency[vertex].getHead(); }
    int getWeight(int u, int v);                // 0 if there is no edge
    int getEdgeCount();
};
