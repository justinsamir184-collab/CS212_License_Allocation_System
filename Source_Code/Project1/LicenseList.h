#pragma once
#ifndef LICENSELIST_H
#define LICENSELIST_H
#include "License.h"
class LicenseBST;

class LicenseList {
private:
    ListNode* head;
    int count;
public:
    int lastSearchSteps;
    LicenseList();
    ~LicenseList();
    bool isEmpty();
    int size();
    ListNode* insertAtEnd(License lic);
    bool removeByKey(string key);
    ListNode* searchByKey(string key);
    ListNode* findAvailable(string softwareName, string today);
    bool hasSoftware(string softwareName);
    int countByStatus(string status);
    int countExpired(string today);
    void sortByKey();
    void display();
};

bool addLicense(LicenseList& inv, LicenseBST& bst, License lic);
bool removeLicense(LicenseList& inv, LicenseBST& bst, string key);
bool updateLicense(LicenseBST& bst, string key, string newSoftware, string newExpiry, string newStatus);

#endif