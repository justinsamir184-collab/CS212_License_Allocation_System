#pragma once
#ifndef HISTORYSTACK_H
#define HISTORYSTACK_H
#include "License.h"
class LicenseList;
class LicenseBST;
class WaitQueue;

struct StackNode {
    string key;
    string userName;
    StackNode* next;
};

class HistoryStack {
private:
    StackNode* top;
    int count;
public:
    HistoryStack();
    ~HistoryStack();
    bool isEmpty();
    int size();
    void push(string key, string userName);
    bool pop(string& key, string& userName);
    bool peek(string& key, string& userName);
    void display();
};

void releaseLicense(LicenseList& inv, LicenseBST& bst, WaitQueue& waitQ, HistoryStack& history, string key);
bool revokeLastAssignment(LicenseBST& bst, HistoryStack& history);

#endif