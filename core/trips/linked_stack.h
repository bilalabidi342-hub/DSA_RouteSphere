#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include "../common.h"

struct UndoEntry {
    int studentId;
    int stopId;
    TripMark previousMark;
    TripMark newMark;
};

// Singly linked-list Stack for undoing the most recent pickup/drop/absence mark.
class LinkedStack {
private:
    struct Node {
        UndoEntry data;
        Node* next;
    };

    Node* topNode;
    int count;

public:
    LinkedStack() : topNode(nullptr), count(0) {}

    ~LinkedStack() {
        clear();
    }

    void clear() {
        Node* curr = topNode;
        while (curr != nullptr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
        topNode = nullptr;
        count = 0;
    }

    bool push(const UndoEntry& entry) {
        Node* node = new Node{entry, topNode};
        topNode = node;
        count++;
        return true;
    }

    bool pop(UndoEntry& outEntry) {
        if (topNode == nullptr) {
            return false;
        }
        Node* top = topNode;
        outEntry = top->data;
        topNode = top->next;
        delete top;
        count--;
        return true;
    }

    bool peek(UndoEntry& outEntry) const {
        if (topNode == nullptr) {
            return false;
        }
        outEntry = topNode->data;
        return true;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
};

#endif
