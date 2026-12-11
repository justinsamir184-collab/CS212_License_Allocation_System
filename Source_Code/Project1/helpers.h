#pragma once
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

string toLower(string s)
{
    for (int i = 0; i < (int)s.length(); ++i)
    {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
    return s;
}

string toUpper(string s)
{
    for (int i = 0; i < (int)s.length(); ++i)
    {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
    return s;
}

bool sameText(string a, string b)
{
    return toLower(a) == toLower(b);
}

string trim(string s)
{
    int start = 0;
    while (start < (int)s.length() && isspace((unsigned char)s[start]))
    {
        start = start + 1;
    }
    int end = (int)s.length() - 1;
    while (end >= start && isspace((unsigned char)s[end]))
    {
        end = end - 1;
    }
    return s.substr(start, end - start + 1);
}

string readLine(string prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, s))
        {
            exit(0);
        }
        s = trim(s);
        if (s != "")
        {
            return s;
        }
        cout << "  Input cannot be empty. Try again." << endl;
    }
}

int readInt(string prompt)
{
    while (true)
    {
        string s = readLine(prompt);
        try
        {
            size_t pos = 0;
            int value = stoi(s, &pos);
            if (pos == s.length())
            {
                return value;
            }
        }
        catch (...)
        {
        }
        cout << "  Please enter a valid number." << endl;
    }
}
