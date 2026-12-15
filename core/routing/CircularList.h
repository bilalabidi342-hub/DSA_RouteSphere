#ifndef CIRCULAR_LIST_H
#define CIRCULAR_LIST_H

// Circular singly linked list representing a daily repeating bus route.
// tail->next points to head so appending at tail and wrapping around are O(1).
class CircularList {
public:
    struct Node {
        int stopId;
        Node* next;
    };

private:
    Node* tail;
    int count;

public:
    CircularList() : tail(nullptr), count(0) {}

    ~CircularList() {
        clear();
    }

    CircularList(const CircularList& other) : tail(nullptr), count(0) {
        copyFrom(other);
    }

    CircularList& operator=(const CircularList& other) {
        if (this != &other) {
            copyFrom(other);
        }
        return *this;
    }

    void clear() {
        if (tail == nullptr) {
            return;
        }
        Node* head = tail->next;
        tail->next = nullptr; // break cycle before linear delete
        Node* curr = head;
        while (curr != nullptr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
        tail = nullptr;
        count = 0;
    }

    void append(int stopId) {
        Node* node = new Node{stopId, nullptr};
        if (tail == nullptr) {
            node->next = node;
            tail = node;
        } else {
            node->next = tail->next;
            tail->next = node;
            tail = node;
        }
        count++;
    }

    void copyFrom(const CircularList& other) {
        clear();
        if (other.tail == nullptr) {
            return;
        }
        Node* curr = other.tail->next;
        for (int i = 0; i < other.count; i++) {
            append(curr->stopId);
            curr = curr->next;
        }
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    const Node* head() const {
        return tail == nullptr ? nullptr : tail->next;
    }

    const Node* getTail() const {
        return tail;
    }

    // Copies up to maxLen stops starting at head (useful for one cycle).
    int toArray(int out[], int maxLen) const {
        if (tail == nullptr || out == nullptr || maxLen <= 0) {
            return 0;
        }
        int n = 0;
        const Node* curr = tail->next;
        while (n < count && n < maxLen) {
            out[n++] = curr->stopId;
            curr = curr->next;
        }
        return n;
    }
};

#endif
