#pragma once
#ifndef LICENSEBST_H
#define LICENSEBST_H
#include "License.h"

struct BSTNode {
    string key;
    ListNode* record;     // points to the node in the inventory list
    BSTNode* left;
    BSTNode* right;
    BSTNode(string k, ListNode* r) {
        key = k;
        record = r;
        left = NULL;
        right = NULL;
    }
};

class LicenseBST {
private:
    BSTNode* root;
    int count;
    int lastSearchSteps;
    BSTNode* insertNode(BSTNode* node, string key, ListNode* rec, bool& inserted);
    BSTNode* removeNode(BSTNode* node, string key, bool& removed);
    BSTNode* getSuccessor(BSTNode* node);
    void inorderPrint(BSTNode* node);
    void preorderPrint(BSTNode* node);
    void destroy(BSTNode* node);
public:
    LicenseBST();
    ~LicenseBST();
    bool isEmpty();
    int size();
    int getLastSteps();
    bool insert(string key, ListNode* rec);
    ListNode* search(string key);
    bool remove(string key);
    void displayInorder();
    void displayPreorder();
    void clear();
};

#endif