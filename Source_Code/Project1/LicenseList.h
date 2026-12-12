#include <iostream>
#include <string>
#pragma once
using namespace std;

struct node {
    string key;
    string software;
    string user;
    bool available;
    node* next;
};
node* head = nullptr;


bool validText(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r')
            return true;
    }
    return false;
}


node* searchlist(string key) {
    node* temp = head;
    while (temp != nullptr) {
        if (temp->key == key)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}


node* createNode(string key, string software) {
    if (!validText(key) || !validText(software)) {
        cout << "Invalid input!\n";
        return nullptr;
    }
    if (searchlist(key) != nullptr) {
        cout << "License key already exists!\n";
        return nullptr;
    }
    node* lk = new node;
    lk->key = key;
    lk->software = software;
    lk->user = "";
    lk->available = true;
    lk->next = nullptr;
    return lk;
}


void insertatbegin(string key, string software) {
    node* lk = createNode(key, software);
    if (lk == nullptr) return;
    lk->next = head;
    head = lk;
    cout << "License added successfully!\n";
}


void insertatend(string key, string software) {
    node* lk = createNode(key, software);
    if (lk == nullptr) return;
    if (head == nullptr)
        head = lk;
    else {
        node* linkedlist = head;
        while (linkedlist->next != nullptr)
            linkedlist = linkedlist->next;
        linkedlist->next = lk;
    }
    cout << "License added successfully!\n";
}


void insertafternode(node* list, string key, string software) {
    if (list == nullptr) {
        cout << "Previous license not found!\n";
        return;
    }
    node* lk = createNode(key, software);
    if (lk == nullptr) return;
    lk->next = list->next;
    list->next = lk;
    cout << "License added successfully!\n";
}


void deleteatbegin() {
    if (head == nullptr) {
        cout << "Inventory is empty!\n";
        return;
    }
    if (!head->available) {
        cout << "Cannot delete assigned license!\n";
        return;
    }
    node* temp = head;
    head = head->next;
    delete temp;
    cout << "License deleted successfully!\n";
}


void deleteatend() {
    if (head == nullptr) {
        cout << "Inventory is empty!\n";
        return;
    }
    if (head->next == nullptr) {
        deleteatbegin();
        return;
    }
    node* linkedlist = head;
    while (linkedlist->next->next != nullptr)
        linkedlist = linkedlist->next;
    node* temp = linkedlist->next;
    if (!temp->available) {
        cout << "Cannot delete assigned license!\n";
        return;
    }
    linkedlist->next = nullptr;
    delete temp;
    cout << "License deleted successfully!\n";
}


void deletenode(string key) {
    node* temp = head;
    node* prev = nullptr;
    while (temp != nullptr && temp->key != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == nullptr) {
        cout << "License not found!\n";
        return;
    }
    if (!temp->available) {
        cout << "Cannot delete assigned license!\n";
        return;
    }
    if (prev == nullptr)
        head = temp->next;
    else
        prev->next = temp->next;
    delete temp;
    cout << "License deleted successfully!\n";
}


void printLicense(node* p) {
    if (p == nullptr) {
        cout << "License not found!\n";
        return;
    }
    cout << "Key: " << p->key << endl;
    cout << "Software: " << p->software << endl;
    if (p->available)
        cout << "Status: Available\nUser: None\n";
    else
        cout << "Status: Assigned\nUser: " << p->user << endl;
    cout << "------------------\n";
}


void printList() {
    if (head == nullptr) {
        cout << "Inventory is empty!\n";
        return;
    }
    int count = 0;
    node* p = head;
    while (p != nullptr) {
        printLicense(p);
        count++;
        p = p->next;
    }
    cout << "Total licenses: " << count << endl;
}


void traverseList() {
    node* temp = head;
    cout << "head -> ";
    while (temp != nullptr) {
        cout << temp->key << " -> ";
        temp = temp->next;
    }
    cout << "nullptr\n";
}


void sortList() {
    bool swapped;
    do {
        swapped = false;
        node* prev = nullptr;
        node* current = head;
        while (current != nullptr && current->next != nullptr) {
            node* next = current->next;
            if (current->software > next->software) {
                current->next = next->next;
                next->next = current;
                if (prev == nullptr)
                    head = next;
                else
                    prev->next = next;
                prev = next;
                swapped = true;
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    } while (swapped);
    cout << "Licenses sorted successfully!\n";
}


void updateLicense(string key, string software) {
    if (!validText(software)) {
        cout << "Invalid software name!\n";
        return;
    }
    node* temp = searchlist(key);
    if (temp == nullptr) {
        cout << "License not found!\n";
        return;
    }
    if (!temp->available) {
        cout << "Cannot update assigned license!\n";
        return;
    }
    temp->software = software;
    cout << "License updated successfully!\n";
}


void cleanup() {
    while (head != nullptr) {
        node* temp = head;
        head = head->next;
        delete temp;
    }
}
