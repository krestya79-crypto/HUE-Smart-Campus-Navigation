#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>

/**
 * @brief Node for custom Queue implementation.
 */
struct QueueNode {
    int data;
    QueueNode* next;

    QueueNode(int val, QueueNode* nxt = nullptr) : data(val), next(nxt) {}
};

/**
 * @brief Custom FIFO Queue using a singly linked list.
 * Maintained with front and rear pointers for O(1) enqueue and dequeue.
 * Used for BFS traversal and connectivity verification.
 */
class Queue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    Queue();
    ~Queue();

    Queue(const Queue& other);
    Queue& operator=(const Queue& other);

    void enqueue(int value);
    int dequeue();
    int peek() const;
    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }
    void clear();
};

#endif // QUEUE_H
