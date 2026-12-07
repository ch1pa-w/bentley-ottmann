#pragma once
#include <iostream>

template <class Key, class Value>
class AVLTree {
public:
    struct Node {
        Key key;
        Value value;
        Node* left;
        Node* right;
        int height;

        Node(Key k, Value v) : key(k), value(v), left(0), right(0), height(1) {}
    };
private:
    Node* root;
    std::size_t count;

    int getHeight(Node* p) { return p ? p->height : 0; }

    int diff(Node* p) { return getHeight(p->left) - getHeight(p->right); }

    void fixHeight(Node* p) {
        int hl = getHeight(p->left);
        int hr = getHeight(p->right);
        p->height = (hl > hr ? hl : hr) + 1;
    }

    Node* rotateRight(Node* p) {
        Node* q = p->left;
        p->left = q->right;
        q->right = p;
        fixHeight(p);
        fixHeight(q);
        return q;
    }

    Node* rotateLeft(Node* q) {
        Node* p = q->right;
        q->right = p->left;
        p->left = q;
        fixHeight(q);
        fixHeight(p);
        return p;
    }

    Node* balance(Node* p) {
        fixHeight(p);
        if (diff(p) == 2) {
            if (diff(p->left) < 0) p->left = rotateLeft(p->left);
            return rotateRight(p);
        }
        if (diff(p) == -2) {
            if (diff(p->right) > 0) p->right = rotateRight(p->right);
            return rotateLeft(p);
        }
        return p;
    }

    Node* recursiveInsert(Node* p, Key k, Value v, bool& added) {
        if (!p) {
            added = true;
            return new Node(k, v);
        }
        if (k < p->key) p->left = recursiveInsert(p->left, k, v, added);
        else if (k > p->key) p->right = recursiveInsert(p->right, k, v, added);
        else {
            p->value = v;
            return p;
        }
        return balance(p);
    }

    Node* recursiveRemove(Node* p, Key k, bool& removed) {
        if (!p) {removed = false; return nullptr;}
        if (k < p->key) {
            p->left = recursiveRemove(p->left, k, removed);
            return removed ? balance(p) : p;
        }
        if (k > p->key) {
            p->right = recursiveRemove(p->right, k, removed);
            return removed ? balance(p) : p;
        }

        removed = true;

        if (p->left == 0 || p->right == 0){
            Node* child = (p->left != 0) ? p->left : p->right;
            delete p;
            return child;
        }

        Node* s = p->right;
        while (s->left != 0) s = s->left;

        p->key = s->key;
        p->value = s->value;
        
        bool f = false;
        p->right = recursiveRemove(p->right, s->key, f);
        
        return balance(p);
    }

    Node* findMin(Node* p) { return p->left ? findMin(p->left) : p; }

    Node* removeMin(Node* p) {
        if (!p->left) {return p->right;}
        p->left = removeMin(p->left);
        return balance(p);
    }

    void recursiveClear(Node* p) {
        if (!p) return;
        recursiveClear(p->left);
        recursiveClear(p->right);
        delete p;
    }
public:
    AVLTree() : root(nullptr), count(0) {}
    ~AVLTree() { clear(); }

    void insert(Key k, Value v) {
        bool added = false;
        root = recursiveInsert(root, k, v, added);
        if (added) ++count;
    }

    void remove(Key k) {
        bool removed = false;
        root = recursiveRemove(root, k, removed);
        if (!removed) {std::cout << "Key " << k.getY(GLOBAL_CURR_X) << " not found\n"; return;}
        --count;
    }

    Value find(Key k) {
        Node* temp = root;
        while (temp) {
            if (k < temp->key) temp = temp->left;
            else if (k > temp->key) temp = temp->right;
            else return temp->value;
        }
        std::cout << "Key not found\n"; return;
    }
    // NEW FOR Bentley-Ottman
    int getSuccessor(Key k) {
        Node* curr = root;
        Node* successor = 0;
        while (curr) {
            if (curr -> key > k) {
                successor = curr;
                curr = curr -> left;
            } else {
                curr = curr -> right;
            }
        }
        if (successor) return successor->value;
        else return -1;
    }

    int getPredecessor(Key k) {
        Node* curr = root;
        Node* predecessor = 0;
        while (curr) {
            if (curr -> key < k) {
                predecessor = curr;
                curr = curr -> right;
            } else {
                curr = curr -> left;
            }
        }
        if (predecessor) return predecessor->value;
        else return -1;
    }

    bool isEmpty() const { return root == nullptr; }
    std::size_t size() const { return count; }
    void clear() {
        recursiveClear(root);
        root = nullptr;
        count = 0;
    }

    void printCount() {
        std::cout << count << std::endl;
    }
};