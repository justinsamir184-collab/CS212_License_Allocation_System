#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Request {
    string user;
    string software;
    Request* next;
};

extern Request* front;
extern Request* rear;

bool queueIsEmpty();
int queueSize();
bool queueIsFull();
bool requestExists(string user, string software);
bool enqueue(string user, string software);
bool dequeue();
void peekQueue();
void getRear();
void displayQueue();
bool dequeueForSoftware(string software, string& user);
void clearQueue();