#include <iostream>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include "Helpers.h"
using namespace std;

string trim(string s) {
    size_t start = 0;
    while (start < s.length() && isspace((unsigned char)s[start]))
        start++;
    size_t end = s.length();
    while (end > start && isspace((unsigned char)s[end - 1]))
        end--;
    return s.substr(start, end - start);
}

string toUpper(string s) {
    for (size_t i = 0; i < s.length(); i++)
        s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

int readInt(string prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cout << endl << "Input closed. Exiting." << endl;
            exit(0);
        }
        line = trim(line);
        bool valid = !line.empty() && line.length() <= 9;
        for (size_t i = 0; i < line.length() && valid; i++) {
            if (!isdigit((unsigned char)line[i]))
                valid = false;
        }
        if (!valid) {
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        int value = atoi(line.c_str());
        if (value < minVal || value > maxVal) {
            cout << "Number must be between " << minVal << " and " << maxVal << "." << endl;
            continue;
        }
        return value;
    }
}

string readLine(string prompt, bool allowEmpty) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cout << endl << "Input closed. Exiting." << endl;
            exit(0);
        }
        line = trim(line);
        if (line.empty() && !allowEmpty) {
            cout << "Input cannot be empty." << endl;
            continue;
        }
        return line;
    }
}

bool isValidDate(string s) {
    if (s.length() != 10 || s[4] != '-' || s[7] != '-')
        return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7)
            continue;
        if (!isdigit((unsigned char)s[i]))
            return false;
    }
    int year = atoi(s.substr(0, 4).c_str());
    int month = atoi(s.substr(5, 2).c_str());
    int day = atoi(s.substr(8, 2).c_str());
    if (year < 2000 || year > 2100 || month < 1 || month > 12)
        return false;
    int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int maxDay = days[month - 1];
    if (month == 2 && leap)
        maxDay = 29;
    return day >= 1 && day <= maxDay;
}

string readDate(string prompt, bool allowEmpty) {
    while (true) {
        string d = readLine(prompt, allowEmpty);
        if (d.empty() && allowEmpty)
            return d;
        if (isValidDate(d))
            return d;
        cout << "Invalid date. Use YYYY-MM-DD (e.g. 2027-12-31)." << endl;
    }
}

string todayString() {
    time_t t = time(NULL);
    tm now;
    localtime_s(&now, &t);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", &now);
    return string(buf);
}