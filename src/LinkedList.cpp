#include "../include/LinkedList.h"

LinkedList::LinkedList() : head(nullptr), count(0) {}

LinkedList::~LinkedList() {
    clear();
}

LinkedList::LinkedList(const LinkedList& other) : head(nullptr), count(0) {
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

void LinkedList::insert(int destination, double distance) {
    // Check if edge already exists to update weight
    EdgeNode* existing = find(destination);
    if (existing != nullptr) {
        existing->distance = distance;
        return;
    }

    // Insert at front (O(1))
    EdgeNode* newNode = new EdgeNode(destination, distance, head);
    head = newNode;
    count++;
}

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
