#pragma once
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct License
{
    string key;
    string software;
    string status;
    string assignedTo;
};

struct Request
{
    string user;
    string software;
};

struct Assignment
{
    string key;
    string user;
    string software;
};

void printHeader()
{
    cout << left << "  " << setw(16) << "KEY" << setw(20) << "SOFTWARE"
        << setw(12) << "STATUS" << "ASSIGNED TO" << endl;
    cout << "  " << string(62, '-') << endl;
}

void printRow(const License& l)
{
    cout << left << "  " << setw(16) << l.key << setw(20) << l.software
        << setw(12) << l.status << l.assignedTo << endl;
}
