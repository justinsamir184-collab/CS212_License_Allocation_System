#ifndef LICENSE_STACK_H
#define LICENSE_STACK_H

#include <iostream>
using namespace std;

class Stack {
private:
    int stack[100];
    int top;
    int n;

public:
    Stack() {
        top = -1;
        n = 100;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == n - 1;
    }

    int size() {
        return top + 1;
    }

    void push(int value) {
        if (isFull()) {
            cout << "Stack Overflow! Cannot push element.\n";
        } else {
            top++;
            stack[top] = value;
            cout << value << " pushed to stack.\n";
        }
    }

    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! Cannot pop element.\n";
        } else {
            cout << stack[top] << " popped from stack.\n";
            top--;
        }
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return -1;
        }
        return stack[top];
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
        } else {
            cout << "Recent license assignments (top to bottom):\n";
            for (int i = top; i >= 0; i--) {
                cout << stack[i] << "\n";
            }
        }
    }
};

#endif
