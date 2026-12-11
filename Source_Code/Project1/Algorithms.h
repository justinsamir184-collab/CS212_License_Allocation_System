#pragma once
#include "records.h"
#include "helpers.h"

// Insertion sort: sorts licenses by software name (A to Z)
void insertionSort(License arr[], int n)
{
    for (int i = 1; i < n; ++i)
    {
        License key = arr[i];
        int j = i - 1;
        while (j >= 0 && toLower(arr[j].software) > toLower(key.software))
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void printArray(License arr[], int n)
{
    printHeader();
    for (int i = 0; i < n; ++i)
    {
        printRow(arr[i]);
    }
}

// Linear search: returns the first index of the software, or -1
int linearSearch(License arr[], int n, string software, int& steps)
{
    steps = 0;
    for (int i = 0; i < n; ++i)
    {
        steps = steps + 1;
        if (sameText(arr[i].software, software))
        {
            return i;
        }
    }
    return -1;
}

// Binary search: the array MUST be sorted by software name.
// Returns the FIRST index of the software, or -1
int binarySearch(License arr[], int n, string software, int& steps)
{
    steps = 0;
    int low = 0;
    int high = n - 1;
    int result = -1;
    string target = toLower(software);

    while (low <= high)
    {
        steps = steps + 1;
        int mid = low + (high - low) / 2;
        string midName = toLower(arr[mid].software);

        if (midName == target)
        {
            result = mid;
            high = mid - 1;
        }
        else if (midName < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return result;
}