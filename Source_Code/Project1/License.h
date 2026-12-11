#pragma once
#ifndef LICENSE_H
#define LICENSE_H
#include <string>
#include <cstddef>
using namespace std;

struct License {
    string key;           // e.g. "ADO-1001"
    string softwareName;  // e.g. "ADOBE"
    string status;        // "AVAILABLE", "ASSIGNED", "REVOKED"
    string assignedUser;  // "" when not assigned
    string expiryDate;    // "YYYY-MM-DD"
};

struct ListNode {
    License data;
    ListNode* next;
};

#endif