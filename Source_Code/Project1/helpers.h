#pragma once
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

inline string trim(const string& s) {
    size_t a = 0;
    while (a < s.size() && isspace((unsigned char)s[a])) a++;
    size_t b = s.size();
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

inline string toUpper(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

inline string readRaw(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) {
        cout << endl << "Input closed. Exiting." << endl;
        exit(0);
    }
    return trim(line);
}

inline int readInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        string line = readRaw(prompt);
        if (line.empty()) {
            cout << "Input cannot be empty." << endl;
            continue;
        }
        bool digitsOnly = true;
        for (size_t i = 0; i < line.size(); i++)
            if (!isdigit((unsigned char)line[i])) digitsOnly = false;
        if (!digitsOnly || line.size() > 9) {
            cout << "Please enter a whole number (digits only)." << endl;
            continue;
        }
        int v = stoi(line);
        if (v < minVal || v > maxVal) {
            cout << "Number must be between " << minVal << " and " << maxVal << "." << endl;
            continue;
        }
        return v;
    }
}

inline string readLine(const string& prompt, bool allowEmpty = false) {
    while (true) {
        string line = readRaw(prompt);
        if (line.empty() && !allowEmpty) {
            cout << "Input cannot be empty." << endl;
            continue;
        }
        return line;
    }
}

inline bool isValidDate(const string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)d[i])) return false;
    }
    int y = stoi(d.substr(0, 4));
    int m = stoi(d.substr(5, 2));
    int day = stoi(d.substr(8, 2));
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    int maxDay = days[m - 1];
    if (m == 2 && leap) maxDay = 29;
    return day >= 1 && day <= maxDay;
}

inline string readDate(const string& prompt, bool allowEmpty = false) {
    while (true) {
        string line = readRaw(prompt);
        if (line.empty()) {
            if (allowEmpty) return "";
            cout << "Input cannot be empty." << endl;
            continue;
        }
        if (isValidDate(line)) return line;
        cout << "Invalid date. Use YYYY-MM-DD (a real date)." << endl;
    }
}

inline string todayString() {
    time_t t = time(NULL);
    tm lt;
    localtime_s(&lt, &t);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", &lt);
    return string(buf);
}