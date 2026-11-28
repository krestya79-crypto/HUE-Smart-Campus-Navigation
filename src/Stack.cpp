#include "../include/Stack.h"

Stack::Stack() : topNode(nullptr), count(0) {}

Stack::~Stack() {
    clear();
}

Stack::Stack(const Stack& other) : topNode(nullptr), count(0) {
    if (other.topNode == nullptr) return;

    // Temporary stack to preserve original order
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

Stack& Stack::operator=(const Stack& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    if (other.topNode == nullptr) return *this;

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

void Stack::push(int value) {
    StackNode* newNode = new StackNode(value, topNode);
    topNode = newNode;
    count++;
}

int Stack::pop() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot pop from empty stack.");
    }

    StackNode* temp = topNode;
    int value = temp->data;
    topNode = topNode->next;
    delete temp;
    count--;
    return value;
}

int Stack::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Cannot peek into empty stack.");
    }
    return topNode->data;
}

void Stack::clear() {
    while (!isEmpty()) {
        pop();
    }
}
