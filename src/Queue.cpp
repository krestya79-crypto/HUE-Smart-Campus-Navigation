#include "../include/Queue.h"

Queue::Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

Queue::~Queue() {
    clear();
}

Queue::Queue(const Queue& other) : frontNode(nullptr), rearNode(nullptr), count(0) {
    QueueNode* curr = other.frontNode;
    while (curr != nullptr) {
        enqueue(curr->data);
        curr = curr->next;
    }
}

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

int Queue::dequeue() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot dequeue from empty queue.");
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

int Queue::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Cannot peek into empty queue.");
    }
    return frontNode->data;
}

void Queue::clear() {
    while (!isEmpty()) {
        dequeue();
    }
}
