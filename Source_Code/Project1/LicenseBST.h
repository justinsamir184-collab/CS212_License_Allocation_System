#pragma once
class LicenseBST {
public:
    bool insert(License lic);                       // false if key already exists (duplicate). Compare keys with normal string < and ==
    bool remove(string key);                         // handles 0, 1 and 2 children
    License search(string key, int &steps);         // steps = number of nodes compared; NULL if not found
    bool isEmpty();
    void displayInOrder();                           // each display: printHeader() then printRow() for every node
    void displayPreOrder();
    void displayPostOrder();
};
