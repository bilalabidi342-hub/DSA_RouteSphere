#ifndef USER_BST_H
#define USER_BST_H

#include "account.h"
#include "account_manager.h"

// Binary Search Tree keyed by Account::getId() for sorted user listings via in-order traversal.
class UserBST {
private:
    struct Node {
        Account data;
        Node* left;
        Node* right;
    };

    Node* root;
    int nodeCount;

    void clearRec(Node* node) {
        if (node == nullptr) {
            return;
        }
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }

    Node* insertRec(Node* node, const Account& acc, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node{acc, nullptr, nullptr};
        }
        if (acc.getId() < node->data.getId()) {
            node->left = insertRec(node->left, acc, inserted);
        } else if (acc.getId() > node->data.getId()) {
            node->right = insertRec(node->right, acc, inserted);
        } else {
            // Reject duplicate ID without overwriting existing record
            inserted = false;
        }
        return node;
    }

    const Account* findRec(const Node* node, int id) const {
        if (node == nullptr) {
            return nullptr;
        }
        if (id == node->data.getId()) {
            return &node->data;
        }
        if (id < node->data.getId()) {
            return findRec(node->left, id);
        }
        return findRec(node->right, id);
    }

    void inOrderRec(const Node* node, Account out[], int maxOut, int& count) const {
        if (node == nullptr || count >= maxOut) {
            return;
        }
        inOrderRec(node->left, out, maxOut, count);
        if (count < maxOut) {
            out[count++] = node->data;
        }
        inOrderRec(node->right, out, maxOut, count);
    }

public:
    UserBST() : root(nullptr), nodeCount(0) {}

    ~UserBST() {
        clear();
    }

    void clear() {
        clearRec(root);
        root = nullptr;
        nodeCount = 0;
    }

    bool insert(const Account& acc) {
        bool inserted = false;
        root = insertRec(root, acc, inserted);
        if (inserted) {
            nodeCount++;
        }
        return inserted;
    }

    void buildFromAccountManager(const AccountManager& mgr) {
        clear();
        for (int i = 0; i < mgr.getTotalAccounts(); i++) {
            const Account* a = mgr.getAccountAt(i);
            if (a != nullptr) {
                insert(*a);
            }
        }
    }

    const Account* find(int id) const {
        return findRec(root, id);
    }

    int inOrder(Account out[], int maxOut) const {
        if (out == nullptr || maxOut <= 0) {
            return 0;
        }
        int count = 0;
        inOrderRec(root, out, maxOut, count);
        return count;
    }

    int size() const {
        return nodeCount;
    }
};

#endif
