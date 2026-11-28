#include "../include/LinkedList.h"
#include <iostream>

using namespace std;

// Constructor: initialize an empty list
LinkedList::LinkedList() {
    head = nullptr;
    count = 0;
}

// Destructor: free all allocated nodes to prevent memory leaks
LinkedList::~LinkedList() {
    clear();
}

// Copy Constructor: creates a deep copy of another linked list
LinkedList::LinkedList(const LinkedList& other) {
    head = nullptr;
    count = 0;
    EdgeNode* curr = other.head;
    EdgeNode* tail = nullptr;

    while (curr != nullptr) {
        EdgeNode* newNode = new EdgeNode(curr->destination, curr->distance);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
        curr = curr->next;
    }
}

// Assignment Operator: safely copies data from another list
LinkedList& LinkedList::operator=(const LinkedList& other) {
    if (this == &other) {
        return *this;
    }
    clear();

    EdgeNode* curr = other.head;
    EdgeNode* tail = nullptr;
    while (curr != nullptr) {
        EdgeNode* newNode = new EdgeNode(curr->destination, curr->distance);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
        curr = curr->next;
    }
    return *this;
}

// Insert an edge: if edge already exists, update distance; otherwise insert at head (O(1))
void LinkedList::insert(int destination, double distance) {
    EdgeNode* existing = find(destination);
    if (existing != nullptr) {
        existing->distance = distance;
        return;
    }

    EdgeNode* newNode = new EdgeNode(destination, distance, head);
    head = newNode;
    count++;
}

// Remove an edge by destination node ID
bool LinkedList::remove(int destination) {
    EdgeNode* curr = head;
    EdgeNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->destination == destination) {
            if (prev == nullptr) {
                head = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            count--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// Find an edge by destination ID; returns pointer to node or nullptr
EdgeNode* LinkedList::find(int destination) const {
    EdgeNode* curr = head;
    while (curr != nullptr) {
        if (curr->destination == destination) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// Delete every node in the linked list
void LinkedList::clear() {
    EdgeNode* curr = head;
    while (curr != nullptr) {
        EdgeNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
    count = 0;
}
