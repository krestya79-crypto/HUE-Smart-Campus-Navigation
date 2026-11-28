#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include "LinkedList.h"
#include "Queue.h"

/**
 * @brief Node metadata in the Campus Navigation Graph.
 */
struct NodeInfo {
    int id;
    std::string code;
    std::string nameEn;
    std::string nameAr;
    double x;
    double y;
    std::string type; // Building, Square, Intersection, Gate, SportsArea, Cafeteria

    NodeInfo() : id(-1), code(""), nameEn(""), nameAr(""), x(0), y(0), type("") {}
    NodeInfo(int _id, const std::string& _code, const std::string& _nameEn,
             const std::string& _nameAr, double _x, double _y, const std::string& _type)
        : id(_id), code(_code), nameEn(_nameEn), nameAr(_nameAr), x(_x), y(_y), type(_type) {}
};

/**
 * @brief Campus Graph representation using a custom pointer-based linked list
 * for every vertex's adjacency list.
 */
class Graph {
private:
    int capacity;
    int numVertices;
    LinkedList* adjList;     // Dynamically allocated array of LinkedLists
    NodeInfo* nodes;         // Dynamically allocated array of NodeInfo

public:
    explicit Graph(int maxVertices = 100);
    ~Graph();

    // Disable copy for clean pointer ownership
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    // Node & Edge management
    bool addNode(int id, const std::string& code, const std::string& nameEn,
                 const std::string& nameAr, double x, double y, const std::string& type);
    bool addEdge(int from, int to, double distance, bool bidirectional = true);

    // Queries
    bool isValidNode(int id) const;
    int getNumVertices() const { return numVertices; }
    int getCapacity() const { return capacity; }
    const NodeInfo& getNodeInfo(int id) const;
    EdgeNode* getNeighbors(int id) const;
    int findNodeByCode(const std::string& code) const;

    // BFS Connectivity check using custom Queue
    bool isConnectedBFS(int start, int target) const;

    // Direct distance between two adjacent nodes (or -1 if not connected)
    double getEdgeDistance(int from, int to) const;
};

#endif // GRAPH_H
