#include <iostream>
#include "records.h"
#include "helpers.h"
#include "Algorithms.h"
using namespace std;

int main()
{
    License arr[4] = {
        { "K3", "Office",    "Available", "" },
        { "K1", "Photoshop", "Available", "" },
        { "K2", "Photoshop", "Available", "" },
        { "K4", "MATLAB",    "Available", "" }
    };
    int n = 4;

    cout << "Original array:" << endl;
    printArray(arr, n);

    insertionSort(arr, n);

    cout << endl << "Sorted by software name:" << endl;
    printArray(arr, n);

    int linearSteps = 0;
    int binarySteps = 0;
    int linearIndex = linearSearch(arr, n, "photoshop", linearSteps);
    int binaryIndex = binarySearch(arr, n, "photoshop", binarySteps);

    cout << endl;
    cout << "Linear search : index " << linearIndex << ", steps " << linearSteps << endl;
    cout << "Binary search : index " << binaryIndex << ", steps " << binarySteps << endl;

    return 0;
}