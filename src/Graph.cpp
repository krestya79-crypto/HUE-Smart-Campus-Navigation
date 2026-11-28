#include "../include/Graph.h"
#include <iostream>
#include <algorithm>

Graph::Graph(int maxVertices) : capacity(maxVertices), numVertices(0) {
    adjList = new LinkedList[capacity];
    nodes = new NodeInfo[capacity];
}

Graph::~Graph() {
    delete[] adjList;
    delete[] nodes;
}

bool Graph::isValidNode(int id) const {
    return id >= 0 && id < capacity && nodes[id].id != -1;
}

bool Graph::addNode(int id, const std::string& code, const std::string& nameEn,
                    const std::string& nameAr, double x, double y, const std::string& type) {
    if (id < 0 || id >= capacity) {
        return false;
    }
    if (nodes[id].id == -1) {
        numVertices++;
    }
    nodes[id] = NodeInfo(id, code, nameEn, nameAr, x, y, type);
    return true;
}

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

const NodeInfo& Graph::getNodeInfo(int id) const {
    if (!isValidNode(id)) {
        static NodeInfo invalidNode;
        return invalidNode;
    }
    return nodes[id];
}

EdgeNode* Graph::getNeighbors(int id) const {
    if (!isValidNode(id)) {
        return nullptr;
    }
    return adjList[id].getHead();
}

int Graph::findNodeByCode(const std::string& code) const {
    for (int i = 0; i < capacity; ++i) {
        if (nodes[i].id != -1 && nodes[i].code == code) {
            return i;
        }
    }
    return -1;
}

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

bool Graph::isConnectedBFS(int start, int target) const {
    if (!isValidNode(start) || !isValidNode(target)) {
        return false;
    }
    if (start == target) {
        return true;
    }

    bool* visited = new bool[capacity]();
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
