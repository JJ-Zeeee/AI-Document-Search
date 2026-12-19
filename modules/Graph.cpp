#include "Graph.h"
#include "Queue.h"

void Graph::addEdge(int u, int v, int weight) {
    adjacency[u].insertSorted(v, weight);
    adjacency[v].insertSorted(u, weight);       // undirected: save it on both sides
}

void Graph::removeVertex(int vertex) {
    ListNode* neighbour = adjacency[vertex].getHead();
    while (neighbour != NULL) {
        adjacency[neighbour->docId].remove(vertex);
        neighbour = neighbour->next;
    }
    adjacency[vertex].clear();
}

void Graph::clear() {
    for (int i = 0; i < MAX_VERTICES; i++)
        adjacency[i].clear();
}

int Graph::BFS(int start, int maxLevel, int result[], int level[], int maxResults) {
    bool visited[MAX_VERTICES];
    int distance[MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i++) {
        visited[i] = false;
        distance[i] = 0;
    }

    int count = 0;
    Queue q;
    visited[start] = true;
    q.enqueue(start);

    while (!q.isEmpty()) {
        int current = q.dequeue();

        if (current != start) {                 // the start itself is not a result
            if (count == maxResults)
                break;
            result[count] = current;
            level[count] = distance[current];
            count++;
        }
        if (distance[current] == maxLevel)
            continue;                           // do not go further than maxLevel

        ListNode* neighbour = adjacency[current].getHead();
        while (neighbour != NULL) {
            int id = neighbour->docId;
            if (!visited[id]) {
                visited[id] = true;
                distance[id] = distance[current] + 1;
                q.enqueue(id);
            }
            neighbour = neighbour->next;
        }
    }
    return count;
}

int Graph::getWeight(int u, int v) {
    ListNode* edge = adjacency[u].search(v);
    if (edge == NULL)
        return 0;
    return edge->value;
}

int Graph::getEdgeCount() {
    int total = 0;
    for (int i = 0; i < MAX_VERTICES; i++)
        total += adjacency[i].getSize();
    return total / 2;                           // every edge is stored twice
}
