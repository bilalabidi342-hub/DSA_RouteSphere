#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

// Singly linked-list FIFO queue for the student waiting list.
// FIFO ensures fairness: the earliest waitlisted child is promoted first when a seat opens.
class LinkedQueue {
private:
    struct Node {
        int value;
        Node* next;
    };

    Node* head;
    Node* tail;
    int count;

public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedQueue() {
        clear();
    }

    void clear() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    bool enqueue(int value) {
        Node* node = new Node{value, nullptr};
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
        return true;
    }

    bool dequeue(int& outValue) {
        if (head == nullptr) {
            return false;
        }
        Node* front = head;
        outValue = front->value;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete front;
        count--;
        return true;
    }

    int peek() const {
        if (head == nullptr) {
            return -1;
        }
        return head->value;
    }

    bool removeValue(int value) {
        Node* prev = nullptr;
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->value == value) {
                if (prev == nullptr) {
                    head = curr->next;
                } else {
                    prev->next = curr->next;
                }
                if (curr == tail) {
                    tail = prev;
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

    bool contains(int value) const {
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->value == value) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    int toArray(int out[], int maxOut) const {
        if (out == nullptr || maxOut <= 0) {
            return 0;
        }
        int n = 0;
        Node* curr = head;
        while (curr != nullptr && n < maxOut) {
            out[n++] = curr->value;
            curr = curr->next;
        }
        return n;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
};

#endif
