#include "../include/Stack.h"
#include <stdexcept>
#include <iostream>

using namespace std;

// Constructor: initialize empty stack with null top
Stack::Stack() {
    topNode = nullptr;
    count = 0;
}

// Destructor: pop all nodes to clean up heap memory
Stack::~Stack() {
    clear();
}

// Copy Constructor: deep copy preserving stack order
Stack::Stack(const Stack& other) {
    topNode = nullptr;
    count = 0;
    if (other.topNode == nullptr) {
        return;
    }

    // Use a temporary stack to maintain the original order
    Stack temp;
    StackNode* curr = other.topNode;
    while (curr != nullptr) {
        temp.push(curr->data);
        curr = curr->next;
    }

    while (!temp.isEmpty()) {
        push(temp.pop());
    }
}

// Assignment Operator: safely copies from another stack
Stack& Stack::operator=(const Stack& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    if (other.topNode == nullptr) {
        return *this;
    }

    Stack temp;
    StackNode* curr = other.topNode;
    while (curr != nullptr) {
        temp.push(curr->data);
        curr = curr->next;
    }

    while (!temp.isEmpty()) {
        push(temp.pop());
    }
    return *this;
}

// Push: add new item to the top of the stack (O(1))
void Stack::push(int value) {
    StackNode* newNode = new StackNode(value, topNode);
    topNode = newNode;
    count++;
}

// Pop: remove and return the top item (O(1))
int Stack::pop() {
    if (isEmpty()) {
        throw runtime_error("Stack is empty. Cannot pop.");
    }

    StackNode* temp = topNode;
    int value = temp->data;
    topNode = topNode->next;
    delete temp;
    count--;
    return value;
}

// Peek: view top item without popping
int Stack::peek() const {
    if (isEmpty()) {
        throw runtime_error("Stack is empty. Cannot peek.");
    }
    return topNode->data;
}

// Clear: pop everything until empty
void Stack::clear() {
    while (!isEmpty()) {
        pop();
    }
}
