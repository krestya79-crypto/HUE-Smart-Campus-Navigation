#include "../include/Graph.h"
#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

// Constructor: allocate dynamic arrays for adjacency lists and node information
Graph::Graph(int maxVertices) {
    capacity = maxVertices;
    numVertices = 0;
    adjList = new LinkedList[capacity];
    nodes = new NodeInfo[capacity];
}

// Destructor: free dynamically allocated arrays
Graph::~Graph() {
    delete[] adjList;
    delete[] nodes;
}

// Check if a node ID is valid and exists in our graph
bool Graph::isValidNode(int id) const {
    if (id < 0 || id >= capacity) {
        return false;
    }
    return nodes[id].id != -1;
}

// Add a campus node (building, gate, square, intersection)
bool Graph::addNode(int id, const string& code, const string& nameEn,
                    const string& nameAr, double x, double y, const string& type) {
    if (id < 0 || id >= capacity) {
        return false;
    }
    if (nodes[id].id == -1) {
        numVertices++;
    }
    nodes[id] = NodeInfo(id, code, nameEn, nameAr, x, y, type);
    return true;
}

// Add an edge: connects two nodes with a distance in meters (bidirectional by default)
bool Graph::addEdge(int from, int to, double distance, bool bidirectional) {
    if (!isValidNode(from) || !isValidNode(to) || distance <= 0.0) {
        return false;
    }

    adjList[from].insert(to, distance);
    if (bidirectional && from != to) {
        adjList[to].insert(from, distance);
    }
    return true;
}

// Get node information by ID
const NodeInfo& Graph::getNodeInfo(int id) const {
    if (!isValidNode(id)) {
        static NodeInfo invalidNode;
        return invalidNode;
    }
    return nodes[id];
}

// Get pointer to the first neighbor in the custom linked list
EdgeNode* Graph::getNeighbors(int id) const {
    if (!isValidNode(id)) {
        return nullptr;
    }
    return adjList[id].getHead();
}

// Search for a node by its campus code (e.g. "E", "D1", "N3", "LIB")
int Graph::findNodeByCode(const string& code) const {
    for (int i = 0; i < capacity; i++) {
        if (nodes[i].id != -1 && nodes[i].code == code) {
            return i;
        }
    }
    return -1;
}

// Get the direct distance between two connected nodes
double Graph::getEdgeDistance(int from, int to) const {
    if (!isValidNode(from) || !isValidNode(to)) {
        return -1.0;
    }
    EdgeNode* edge = adjList[from].find(to);
    if (edge != nullptr) {
        return edge->distance;
    }
    return -1.0;
}

// Check connectivity between two nodes using Breadth-First Search (BFS) and custom Queue
bool Graph::isConnectedBFS(int start, int target) const {
    if (!isValidNode(start) || !isValidNode(target)) {
        return false;
    }
    if (start == target) {
        return true;
    }

    bool* visited = new bool[capacity];
    for (int i = 0; i < capacity; i++) {
        visited[i] = false;
    }

    Queue queue;
    visited[start] = true;
    queue.enqueue(start);

    bool reachable = false;

    while (!queue.isEmpty()) {
        int current = queue.dequeue();

        if (current == target) {
            reachable = true;
            break;
        }

        EdgeNode* edge = adjList[current].getHead();
        while (edge != nullptr) {
            int neighbor = edge->destination;
            if (isValidNode(neighbor) && !visited[neighbor]) {
                visited[neighbor] = true;
                queue.enqueue(neighbor);
            }
            edge = edge->next;
        }
    }

    delete[] visited;
    return reachable;
}
