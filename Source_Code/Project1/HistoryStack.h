#include <iostream>
#include <string>
#pragma once
using namespace std;

struct Assignment {
    string user;
    string key;
    string software;
    Assignment* next;
};
Assignment* top = nullptr;

const int STACK_MAX = 100;

bool stackIsEmpty() {
    if (top == nullptr)
        return true;
    else
        return false;
}

int stackSize() {
    int count = 0;
    Assignment* temp = top;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

bool stackIsFull() {
    if (stackSize() >= STACK_MAX)
        return true;
    else
        return false;
}

void pushAssignment(string user, string key, string software) {
    if (stackIsFull()) {
        Assignment* prev = top;
        while (prev->next->next != nullptr)
            prev = prev->next;
        delete prev->next;
        prev->next = nullptr;
    }
    Assignment* temp = new Assignment;
    temp->user = user;
    temp->key = key;
    temp->software = software;
    temp->next = top;
    top = temp;
}

bool popAssignment() {
    if (stackIsEmpty()) {
        cout << "Stack Underflow (no history records)" << endl;
        return false;
    }
    Assignment* temp = top;
    cout << "History record removed: " << temp->user << " - " << temp->software << " (" << temp->key << ")" << endl;
    top = top->next;
    delete temp;
    return true;
}

void peekAssignment() {
    if (stackIsEmpty()) {
        cout << "Stack is empty" << endl;
        return;
    }
    cout << "Latest assignment: " << top->user << " - " << top->software << " (" << top->key << ")" << endl;
}

void displayHistory() {
    if (stackIsEmpty()) {
        cout << "Stack is empty" << endl;
        return;
    }
    cout << "Recent assignments (latest first):" << endl;
    int i = 1;
    Assignment* temp = top;
    while (temp != nullptr) {
        cout << i << ". " << temp->user << " - " << temp->software << " (" << temp->key << ")" << endl;
        i++;
        temp = temp->next;
    }
    cout << "Total records: " << stackSize() << "/" << STACK_MAX << endl;
}

void clearStack() {
    Assignment* temp;
    while (top != nullptr) {
        temp = top;
        top = top->next;
        delete temp;
    }
}
