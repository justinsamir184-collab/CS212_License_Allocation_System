#include <iostream>
#include <string>
#include "helpers.h"
#include "LicenseList.h"
#include "LicenseBST.h"
#include "WaitQueue.h"
#include "HistoryStack.h"
using namespace std;

TreeNode* root = nullptr;

bool softwareExists(string software) {
    node* temp = head;
    while (temp != nullptr) {
        if (temp->software == software)
            return true;
        temp = temp->next;
    }
    return false;
}

node* findAvailable(string software) {
    node* temp = head;
    while (temp != nullptr) {
        if (temp->software == software && temp->available)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

void assignTo(node* lic, string user) {
    lic->available = false;
    lic->user = user;
    pushAssignment(user, lic->key, lic->software);
    cout << "License " << lic->key << " (" << lic->software << ") assigned to " << user << endl;
}

void serveWaiting(node* lic) {
    if (lic == nullptr || !lic->available)
        return;
    string waitingUser;
    if (dequeueForSoftware(lic->software, waitingUser)) {
        cout << waitingUser << " was waiting in the queue." << endl;
        assignTo(lic, waitingUser);
    }
}

bool userHolds(string user, string software) {
    node* temp = head;
    while (temp != nullptr) {
        if (!temp->available && temp->user == user && temp->software == software)
            return true;
        temp = temp->next;
    }
    return false;
}

void showMenu() {
    cout << endl;
    cout << "===== Software License Allocation System =====" << endl;
    cout << "1.  Add license" << endl;
    cout << "2.  Delete license" << endl;
    cout << "3.  Update license" << endl;
    cout << "4.  Search license (BST)" << endl;
    cout << "5.  Display all licenses" << endl;
    cout << "6.  Sort licenses by software" << endl;
    cout << "7.  Display BST" << endl;
    cout << "8.  Request license" << endl;
    cout << "9.  Release license" << endl;
    cout << "10. Revoke last assignment" << endl;
    cout << "11. View waiting queue" << endl;
    cout << "12. View assignment history" << endl;
    cout << "13. Cancel oldest waiting request" << endl;
    cout << "14. Exit" << endl;
}

void addOption() {
    string key = toUpper(readLine("Enter license key: "));
    if (searchlist(key) != nullptr) {
        cout << "License key already exists!" << endl;
        return;
    }
    string software = toUpper(readLine("Enter software name: "));
    insertatend(key, software);
    node* lic = searchlist(key);
    if (lic != nullptr) {
        root = insertBST(root, lic);
        serveWaiting(lic);
    }
}

void deleteOption() {
    if (head == nullptr) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    string key = toUpper(readLine("Enter license key to delete: "));
    node* lic = searchlist(key);
    if (lic == nullptr) {
        cout << "License not found!" << endl;
        return;
    }
    if (!lic->available) {
        cout << "Cannot delete assigned license!" << endl;
        return;
    }
    root = deleteBST(root, key);
    deletenode(key);
}

void updateOption() {
    if (head == nullptr) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    string key = toUpper(readLine("Enter license key to update: "));
    string software = toUpper(readLine("Enter new software name: "));
    updateLicense(key, software);
    serveWaiting(searchlist(key));
}

void searchOption() {
    if (root == nullptr) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    string key = toUpper(readLine("Enter license key to search: "));
    node* lic = searchBST(root, key);
    printLicense(lic);
}

void sortOption() {
    if (head == nullptr) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    sortList();
    printList();
}

void treeOption() {
    if (root == nullptr) {
        cout << "BST is empty." << endl;
        return;
    }
    cout << "Inorder:    ";
    inorder(root);
    cout << endl;
    cout << "Preorder:   ";
    preorder(root);
    cout << endl;
    cout << "Postorder:  ";
    postorder(root);
    cout << endl;
    cout << "Level order: ";
    levelOrder(root);
    cout << "Height: " << bstHeight(root) << endl;
}

void requestOption() {
    if (head == nullptr) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    string user = toUpper(readLine("Enter user name: "));
    string software = toUpper(readLine("Enter software name: "));
    if (!softwareExists(software)) {
        cout << "Software " << software << " is not in the inventory." << endl;
        return;
    }
    if (userHolds(user, software)) {
        cout << user << " already holds a license for " << software << endl;
        return;
    }
    node* lic = findAvailable(software);
    if (lic != nullptr) {
        assignTo(lic, user);
    } else {
        cout << "No license of " << software << " is free." << endl;
        enqueue(user, software);
    }
}


void releaseOption() {
    if (head == nullptr) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    string key = toUpper(readLine("Enter license key to release: "));
    node* lic = searchBST(root, key);
    if (lic == nullptr) {
        cout << "License not found!" << endl;
        return;
    }
    if (lic->available) {
        cout << "License " << key << " is not currently assigned." << endl;
        return;
    }
    cout << "License " << key << " released by " << lic->user << "." << endl;
    lic->available = true;
    lic->user = "";
    serveWaiting(lic);
}

void revokeOption() {
    if (stackIsEmpty()) {
        cout << "Stack Underflow (no history records)" << endl;
        return;
    }
    bool done = false;
    while (!done && !stackIsEmpty()) {
        string key = top->key;
        string user = top->user;
        popAssignment();
        node* lic = searchBST(root, key);
        if (lic != nullptr && !lic->available && lic->user == user) {
            lic->available = true;
            lic->user = "";
            cout << "License " << key << " revoked from " << user << "." << endl;
            done = true;
            serveWaiting(lic);
        } else {
            cout << "Skipped old record for " << key << " (already released, reassigned or removed)." << endl;
        }
    }
    if (!done)
        cout << "No valid assignment to revoke." << endl;
}

int main() {
    int choice;
    do {
        showMenu();
        choice = readInt("Enter your choice: ", 1, 14);
        switch (choice) {
        case 1:
            addOption();
            break;
        case 2:
            deleteOption();
            break;
        case 3:
            updateOption();
            break;
        case 4:
            searchOption();
            break;
        case 5:
            printList();
            break;
        case 6:
            sortOption();
            break;
        case 7:
            treeOption();
            break;
        case 8:
            requestOption();
            break;
        case 9:
            releaseOption();
            break;
        case 10:
            revokeOption();
            break;
        case 11:
            peekQueue();
            displayQueue();
            break;
        case 12:
           peekAssignment();
           displayHistory();
           break;
        case 13:
           dequeue();
           break;
        case 14:
             cout << "Goodbye." << endl;
          break;
        default:
            cout << "Invalid Choice" << endl;
        }
    } while (choice != 14);
    clearQueue();
    clearStack();
    cleanup();
    return 0;
}
