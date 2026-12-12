#pragma once

#include <iostream>
#include <string>
#include "LicenseList.h"

using namespace std;

struct TreeNode {
    node* data;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* createTreeNode(node* licNode) {
    TreeNode* newNode = new TreeNode;
    newNode->data = licNode;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

TreeNode* insertBST(TreeNode* currentRoot, node* licNode) {
    if (licNode == nullptr) {
        return currentRoot;
    }
    if (currentRoot == nullptr) {
        return createTreeNode(licNode);
    }
    if (licNode->key < currentRoot->data->key) {
        currentRoot->left = insertBST(currentRoot->left, licNode);
    } else if (licNode->key > currentRoot->data->key) {
        currentRoot->right = insertBST(currentRoot->right, licNode);
    } else {
        cout << "Duplicate license key in BST: " << licNode->key << "\n";
    }
    return currentRoot;
}

node* searchBST(TreeNode* currentRoot, string key) {
    if (currentRoot == nullptr) {
        return nullptr;
    }
    if (key == currentRoot->data->key) {
        return currentRoot->data;
    } else if (key < currentRoot->data->key) {
        return searchBST(currentRoot->left, key);
    } else {
        return searchBST(currentRoot->right, key);
    }
}

TreeNode* minimumBST(TreeNode* currentRoot) {
    if (currentRoot == nullptr) {
        return nullptr;
    }
    while (currentRoot->left != nullptr) {
        currentRoot = currentRoot->left;
    }
    return currentRoot;
}

TreeNode* deleteBST(TreeNode* currentRoot, string key) {
    if (currentRoot == nullptr) {
        return nullptr;
    }
    if (key < currentRoot->data->key) {
        currentRoot->left = deleteBST(currentRoot->left, key);
    } else if (key > currentRoot->data->key) {
        currentRoot->right = deleteBST(currentRoot->right, key);
    } else {
        if (currentRoot->left == nullptr) {
            TreeNode* temp = currentRoot->right;
            delete currentRoot;
            return temp;
        }
        if (currentRoot->right == nullptr) {
            TreeNode* temp = currentRoot->left;
            delete currentRoot;
            return temp;
        }
        TreeNode* succ = minimumBST(currentRoot->right);
        currentRoot->data = succ->data;
        currentRoot->right = deleteBST(currentRoot->right, succ->data->key);
    }
    return currentRoot;
}

void inorder(TreeNode* currentRoot) {
    if (currentRoot == nullptr) {
        return;
    }
    inorder(currentRoot->left);
    cout << currentRoot->data->key << " (" << currentRoot->data->software << ") ";
    inorder(currentRoot->right);
}

void preorder(TreeNode* currentRoot) {
    if (currentRoot == nullptr) {
        return;
    }
    cout << currentRoot->data->key << " (" << currentRoot->data->software << ") ";
    preorder(currentRoot->left);
    preorder(currentRoot->right);
}

void postorder(TreeNode* currentRoot) {
    if (currentRoot == nullptr) {
        return;
    }
    postorder(currentRoot->left);
    postorder(currentRoot->right);
    cout << currentRoot->data->key << " (" << currentRoot->data->software << ") ";
}

int bstHeight(TreeNode* currentRoot) {
    if (currentRoot == nullptr) {
        return 0;
    }
    int leftH = bstHeight(currentRoot->left);
    int rightH = bstHeight(currentRoot->right);
    if (leftH > rightH) {
        return leftH + 1;
    }
    return rightH + 1;
}

void printGivenLevel(TreeNode* currentRoot, int level) {
    if (currentRoot == nullptr) {
        return;
    }
    if (level == 1) {
        cout << currentRoot->data->key << " ";
    } else if (level > 1) {
        printGivenLevel(currentRoot->left, level - 1);
        printGivenLevel(currentRoot->right, level - 1);
    }
}

void levelOrder(TreeNode* currentRoot) {
    if (currentRoot == nullptr) {
        cout << "BST is empty.\n";
        return;
    }
    int h = bstHeight(currentRoot);
    for (int i = 1; i <= h; i++) {
        printGivenLevel(currentRoot, i);
    }
    cout << "\n";
}
