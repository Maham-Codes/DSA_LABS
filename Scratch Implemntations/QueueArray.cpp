#include <iostream>
using namespace std;

/*---------------------------------------------------------
    TASK: Implement Queue using Array (Scratch Implementation)
    Operations: enqueue(), dequeue(), frontElement(),
                isEmpty(), isFull(), display()
----------------------------------------------------------*/

class Queue {
private:
    int arr[100];   // Array to store queue elements
    int front, rear; // Pointers for front and rear
    int capacity;    // Maximum capacity of queue

public:
    // Constructor to initialize queue
    Queue(int size = 100) {
        capacity = size;
        front = -1;
        rear = -1;
    }

    // Enqueue — Add element to the end (rear)
    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow! Cannot add " << value << endl;
            return;
        }

        if (front == -1) front = 0; // first element case
        arr[++rear] = value;
        cout << value << " added to the queue.\n";
    }

    // Dequeue — Remove element from the front
    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow! No elements to remove.\n";
            return;
        }

        cout << arr[front] << " removed from the queue.\n";
        front++;

        // If queue becomes empty after removing
        if (front > rear) {
            front = -1;
            rear = -1;
        }
    }

    // Peek — Display the element at the front
    void frontElement() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Front element: " << arr[front] << endl;
    }

    // Check if queue is empty
    bool isEmpty() {
        return (front == -1 || front > rear);
    }

    // Check if queue is full
    bool isFull() {
        return rear == capacity - 1;
    }

    // Display all queue elements (front to rear)
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Queue elements (front → rear): ";
        for (int i = front; i <= rear; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

/*---------------------------------------------------------
    DRIVER FUNCTION — Demonstrating all Queue operations
----------------------------------------------------------*/

int main() {
    Queue q(5); // Create a queue with capacity 5

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.display();

    q.frontElement();

    q.dequeue();
    q.display();

    q.enqueue(40);
    q.enqueue(50);
    q.enqueue(60); // Will cause overflow

    q.display();

    return 0;
}
