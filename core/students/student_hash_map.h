#ifndef STUDENT_HASH_MAP_H
#define STUDENT_HASH_MAP_H

// Custom separate-chaining hash map for studentId -> array index (O(1) average lookup).
class StudentHashMap {
private:
    struct Node {
        int key;
        int value;
        Node* next;
    };

    static const int BUCKETS = 127;
    Node* table[BUCKETS];
    int count;

    int hash(int key) const {
        unsigned int u = static_cast<unsigned int>(key);
        return static_cast<int>(u % BUCKETS);
    }

public:
    StudentHashMap() : count(0) {
        for (int i = 0; i < BUCKETS; i++) {
            table[i] = nullptr;
        }
    }

    ~StudentHashMap() {
        clear();
    }

    void clear() {
        for (int i = 0; i < BUCKETS; i++) {
            Node* curr = table[i];
            while (curr != nullptr) {
                Node* next = curr->next;
                delete curr;
                curr = next;
            }
            table[i] = nullptr;
        }
        count = 0;
    }

    bool insertOrUpdate(int key, int value) {
        int idx = hash(key);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value;
                return true;
            }
            curr = curr->next;
        }
        Node* node = new Node{key, value, table[idx]};
        table[idx] = node;
        count++;
        return true;
    }

    bool get(int key, int& outValue) const {
        int idx = hash(key);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                outValue = curr->value;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool contains(int key) const {
        int dummy = 0;
        return get(key, dummy);
    }

    bool remove(int key) {
        int idx = hash(key);
        Node* prev = nullptr;
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    table[idx] = curr->next;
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

    int size() const {
        return count;
    }
};

#endif
