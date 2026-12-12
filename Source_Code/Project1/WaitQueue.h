#pragma once
#include <iostream>
#include <string>
using namespace std;



struct Request {
    string user;
    string software;
    Request* next;
};

Request* front = nullptr;
Request* rear = nullptr;

const int QUEUE_MAX = 100;


bool queueIsEmpty() {
    if (front == nullptr)
        return true;
    else
        return false;
}

int queueSize() {
    int count = 0;
    Request* temp = front;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}


bool queueIsFull() {
    if (queueSize() >= QUEUE_MAX)
        return true;
    else
        return false;
}


bool requestExists(string user, string software) {
    Request* temp = front;
    while (temp != nullptr) {
        if (temp->user == user && temp->software == software)
            return true;
        temp = temp->next;
    }
    return false;
}


bool enqueue(string user, string software) {
    if (user == "" || software == "") {
        cout << "Invalid request data" << endl;
        return false;
    }
    if (queueIsFull()) {
        cout << "Queue Overflow" << endl;
        return false;
    }
    if (requestExists(user, software)) {
        cout << "Duplicate request rejected" << endl;
        return false;
    }
    Request* temp = new Request;
    temp->user = user;
    temp->software = software;
    temp->next = nullptr;
    if (rear == nullptr) {
        front = temp;
        rear = temp;
    }
    else {
        rear->next = temp;
        rear = temp;
    }
    cout << user << " is now waiting for " << software << endl;
    return true;
}


bool dequeue() {
    Request* temp = front;
    if (front == nullptr) {
        cout << "Queue Underflow" << endl;
        return false;
    }
    cout << "Request deleted from queue is : " << front->user << " - " << front->software << endl;
    front = front->next;
    if (front == nullptr)
        rear = nullptr;
    delete temp;
    return true;
}


void peekQueue() {
    if (queueIsEmpty()) {
        cout << "Queue is empty" << endl;
        return;
    }
    cout << "Oldest request: " << front->user << " - " << front->software << endl;
}


void getRear() {
    if (queueIsEmpty()) {
        cout << "Queue is empty" << endl;
        return;
    }
    cout << "Newest request: " << rear->user << " - " << rear->software << endl;
}


void displayQueue() {
    Request* temp = front;
    if (queueIsEmpty()) {
        cout << "Queue is empty" << endl;
        return;
    }
    cout << "Waiting requests (oldest first):" << endl;
    int i = 1;
    while (temp != nullptr) {
        cout << i << ". " << temp->user << " - " << temp->software << endl;
        i++;
        temp = temp->next;
    }
    cout << "Total waiting: " << queueSize() << "/" << QUEUE_MAX << endl;
}


bool dequeueForSoftware(string software, string& user) {
    Request* prev = nullptr;
    Request* temp = front;
    while (temp != nullptr && temp->software != software) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == nullptr)
        return false;
    user = temp->user;
    if (prev == nullptr)
        front = temp->next;
    else
        prev->next = temp->next;
    if (temp == rear)
        rear = prev;
    delete temp;
    return true;
}


void clearQueue() {
    Request* temp;
    while (front != nullptr) {
        temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
}
