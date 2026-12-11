#pragma once
#ifndef WAITQUEUE_H
#define WAITQUEUE_H
#include "License.h"
class LicenseList;
class HistoryStack;

struct QueueNode {
    string userName;
    string softwareName;
    QueueNode* next;
};

class WaitQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;
public:
    WaitQueue();
    ~WaitQueue();
    bool isEmpty();
    int size();
    void enqueue(string user, string software);
    bool dequeue(string& user, string& software);
    bool peekFront(string& user, string& software);
    bool isWaiting(string user, string software);
    bool removeFirstFor(string software, string& user);
    void display();
};

void requestLicense(LicenseList& inv, WaitQueue& waitQ, HistoryStack& history, string user, string software);
int serveQueue(LicenseList& inv, WaitQueue& waitQ, HistoryStack& history, string software);

#endif