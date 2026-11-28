#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>

/**
 * @brief Represents a directed/undirected edge in the graph's adjacency list.
 */
struct EdgeNode {
    int destination;
    double distance;
    EdgeNode* next;

    EdgeNode(int dest, double dist, EdgeNode* nxt = nullptr)
        : destination(dest), distance(dist), next(nxt) {}
};

/**
 * @brief Custom singly linked list used for graph adjacency lists.
 * Implements proper pointer-based dynamic memory management.
 */
class LinkedList {
private:
    EdgeNode* head;
    int count;

public:
    LinkedList();
    ~LinkedList();

    // Copy semantics
    LinkedList(const LinkedList& other);
    LinkedList& operator=(const LinkedList& other);

    // Core operations
    void insert(int destination, double distance);
    bool remove(int destination);
    EdgeNode* find(int destination) const;
    void clear();

    // Query operations
    int size() const { return count; }
    bool isEmpty() const { return head == nullptr; }
    EdgeNode* getHead() const { return head; }
};

#endif // LINKED_LIST_H
