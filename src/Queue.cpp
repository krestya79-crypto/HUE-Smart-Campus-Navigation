#include "../include/Queue.h"
#include <stdexcept>
#include <iostream>

using namespace std;

// Constructor: create empty queue with null front and rear
Queue::Queue() {
    frontNode = nullptr;
    rearNode = nullptr;
    count = 0;
}

// Destructor: dequeue all nodes to clean up memory
Queue::~Queue() {
    clear();
}

// Copy Constructor: deep copy from another queue
Queue::Queue(const Queue& other) {
    frontNode = nullptr;
    rearNode = nullptr;
    count = 0;
    QueueNode* curr = other.frontNode;
    while (curr != nullptr) {
        enqueue(curr->data);
        curr = curr->next;
    }
}

// Assignment Operator: safely copies from another queue
Queue& Queue::operator=(const Queue& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    QueueNode* curr = other.frontNode;
    while (curr != nullptr) {
        enqueue(curr->data);
        curr = curr->next;
    }
    return *this;
}

// Enqueue: add item to the back of the queue (O(1))
void Queue::enqueue(int value) {
    QueueNode* newNode = new QueueNode(value);
    if (isEmpty()) {
        frontNode = newNode;
        rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
}

// Dequeue: remove and return item from the front of the queue (O(1))
int Queue::dequeue() {
    if (isEmpty()) {
        throw runtime_error("Queue is empty. Cannot dequeue.");
    }

    QueueNode* temp = frontNode;
    int value = temp->data;
    frontNode = frontNode->next;

    if (frontNode == nullptr) {
        rearNode = nullptr;
    }

    delete temp;
    count--;
    return value;
}

// Peek: view front item without removing it
int Queue::peek() const {
    if (isEmpty()) {
        throw runtime_error("Queue is empty. Cannot peek.");
    }
    return frontNode->data;
}

// Clear: remove all items
void Queue::clear() {
    while (!isEmpty()) {
        dequeue();
    }
}
