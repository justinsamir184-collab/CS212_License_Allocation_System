#pragma once
#ifndef HELPERS_H
#define HELPERS_H
#include <string>
using namespace std;

string trim(string s);
string toUpper(string s);
int readInt(string prompt, int minVal, int maxVal);
string readLine(string prompt, bool allowEmpty = false);
bool isValidDate(string s);
string readDate(string prompt, bool allowEmpty = false);
string todayString();

#endif