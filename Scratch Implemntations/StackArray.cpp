#include <iostream>
using namespace std;

/*---------------------------------------------------------
    TASK: Implement Stack using Array (Scratch Implementation)
    Operations: push(), pop(), peek(), isEmpty(), isFull(), display()
----------------------------------------------------------*/

class Stack {
private:
    int arr[100];   // Array to hold stack elements
    int top;        // Index of the top element
    int capacity;   // Maximum size of the stack

public:
    // Constructor to initialize stack
    Stack(int size = 100) {
        capacity = size;
        top = -1;   // Empty stack indicator
    }

    // Push operation — adds element to top of stack
    void push(int value) {
        if (top == capacity - 1) {       // Stack overflow check
            cout << "Stack Overflow! Cannot push " << value << endl;
            return;
        }
        arr[++top] = value;              // Increment top, then add value
        cout << value << " pushed onto stack.\n";
    }

    // Pop operation — removes element from top of stack
    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow! Nothing to pop.\n";
            return;
        }
        cout << arr[top--] << " popped from stack.\n"; // Return top then decrease
    }

    // Peek operation — view top element without removing it
    void peek() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Top element: " << arr[top] << endl;
    }

    // Check if stack is empty
    bool isEmpty() {
        return top == -1;
    }

    // Check if stack is full
    bool isFull() {
        return top == capacity - 1;
    }

    // Display all stack elements (top to bottom)
    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Stack elements (top to bottom): ";
        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

/*---------------------------------------------------------
    DRIVER FUNCTION — Demonstrating all stack operations
----------------------------------------------------------*/

int main() {
    Stack s(5);   // Create a stack of size 5

    s.push(10);
    s.push(20);
    s.push(30);
    s.display();

    s.peek();

    s.pop();
    s.display();

    s.push(40);
    s.push(50);
    s.push(60);  // Should show overflow message

    s.display();

    return 0;
}
