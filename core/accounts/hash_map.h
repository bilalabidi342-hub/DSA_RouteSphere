#ifndef ACCOUNT_HASH_MAP_H
#define ACCOUNT_HASH_MAP_H

#include "../common.h"
#include <cstring>

// Separate-chaining hash map for integer keys -> int values (e.g., userId -> array index).
class IntHashMap {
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
    IntHashMap() : count(0) {
        for (int i = 0; i < BUCKETS; i++) {
            table[i] = nullptr;
        }
    }

    ~IntHashMap() {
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

// Separate-chaining hash map for C-string keys -> int values (e.g., username -> array index).
class StringHashMap {
private:
    struct Node {
        char key[MAX_NAME];
        int value;
        Node* next;
    };

    static const int BUCKETS = 127;
    Node* table[BUCKETS];
    int count;

    int hash(const char* key) const {
        unsigned long h = 5381;
        for (int i = 0; key[i] != '\0'; i++) {
            h = ((h << 5) + h) + static_cast<unsigned char>(key[i]);
        }
        return static_cast<int>(h % BUCKETS);
    }

public:
    StringHashMap() : count(0) {
        for (int i = 0; i < BUCKETS; i++) {
            table[i] = nullptr;
        }
    }

    ~StringHashMap() {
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

    bool insertOrUpdate(const char* key, int value) {
        if (key == nullptr || key[0] == '\0' || std::strlen(key) >= MAX_NAME) {
            return false;
        }
        int idx = hash(key);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (std::strcmp(curr->key, key) == 0) {
                curr->value = value;
                return true;
            }
            curr = curr->next;
        }
        Node* node = new Node;
        std::strcpy(node->key, key);
        node->value = value;
        node->next = table[idx];
        table[idx] = node;
        count++;
        return true;
    }

    bool get(const char* key, int& outValue) const {
        if (key == nullptr || key[0] == '\0') {
            return false;
        }
        int idx = hash(key);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (std::strcmp(curr->key, key) == 0) {
                outValue = curr->value;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool contains(const char* key) const {
        int dummy = 0;
        return get(key, dummy);
    }

    bool remove(const char* key) {
        if (key == nullptr || key[0] == '\0') {
            return false;
        }
        int idx = hash(key);
        Node* prev = nullptr;
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (std::strcmp(curr->key, key) == 0) {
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
