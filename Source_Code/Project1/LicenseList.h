#pragma once
#ifndef LICENSELIST_H
#define LICENSELIST_H

#include <iostream>
#include <string>
using namespace std;

// 1. Structure and head (Lab 5)
struct node
{
    string key;
    string software;
    string user;
    bool available;
    node* next;
};

extern node* head;

bool validText(string text);
node* searchlist(string key);
node* createNode(string key, string software);
void insertatbegin(string key, string software);
void insertatend(string key, string software);
void insertafternode(node* list, string key, string software);
void deleteatbegin();
void deleteatend();
void deletenode(string key);
void printLicense(node* p);
void printList();
void traverseList();
void sortList();
void updateLicense(string key, string software);
void cleanup();

#endif
void deleteatend();
void deletenode(std::string key);


void printLicense(node* p);
void printList();
void traverseList();
void sortList();
void updateLicense(std::string key, std::string software);


void cleanup();

#endifeBST& bst, string key);
bool updateLicense(LicenseBST& bst, string key, string newSoftware, string newExpiry, string newStatus);

#endif
