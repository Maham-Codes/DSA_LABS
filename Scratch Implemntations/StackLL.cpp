#include <iostream>
using namespace std;

/*-------------------------------------------
   STACK IMPLEMENTATION USING LINKED LIST
--------------------------------------------*/

// Node structure
class Node {
public:
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

// Stack class
class Stack {
private:
    Node* top;   // points to the top of stack

public:
    Stack() {
        top = nullptr;
    }

    // PUSH operation (insert at top)
    void push(int val) {
        Node* newNode = new Node(val);
        newNode->next = top;
        top = newNode;
        cout << val << " pushed to stack.\n";
    }

    // POP operation (remove from top)
    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! No elements to pop.\n";
            return;
        }
        Node* temp = top;
        cout << "Popped: " << temp->data << endl;
        top = top->next;
        delete temp;
    }

    // PEEK operation (view top element)
    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return -1;
        }
        return top->data;
    }

    // Check if stack is empty
    bool isEmpty() {
        return top == nullptr;
    }

    // Display stack contents
    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Stack (top → bottom): ";
        Node* temp = top;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};
