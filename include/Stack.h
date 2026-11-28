#ifndef STACK_H
#define STACK_H

#include <stdexcept>

/**
 * @brief Node for custom Stack implementation.
 */
struct StackNode {
    int data;
    StackNode* next;

    StackNode(int val, StackNode* nxt = nullptr) : data(val), next(nxt) {}
};

/**
 * @brief Custom LIFO Stack using a singly linked list.
 * Maintained with a top pointer for O(1) push and pop.
 * Used for route reconstruction and path reversal after Dijkstra.
 */
class Stack {
private:
    StackNode* topNode;
    int count;

public:
    Stack();
    ~Stack();

    Stack(const Stack& other);
    Stack& operator=(const Stack& other);

    void push(int value);
    int pop();
    int peek() const;
    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }
    void clear();
};

#endif // STACK_H
