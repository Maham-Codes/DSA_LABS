#include <iostream>
using namespace std;

/*---------------------------------------------------------
    TASK: Implement Circular Queue using Array
    Operations: enqueue(), dequeue(), frontElement(),
                isEmpty(), isFull(), display()
----------------------------------------------------------*/

class CircularQueue {
private:
    int arr[100];     // Array for queue elements
    int front, rear;  // Pointers
    int capacity;     // Queue size

public:
    // Constructor
    CircularQueue(int size = 5) {
        capacity = size;
        front = -1;
        rear = -1;
    }

    // Check if queue is empty
    bool isEmpty() {
        return (front == -1);
    }

    // Check if queue is full (circular condition)
    bool isFull() {
        return ((rear + 1) % capacity == front);
    }

    // Enqueue — add element to rear
    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow! Cannot add " << value << endl;
            return;
        }

        // If queue is empty
        if (front == -1)
            front = 0;

        // Move rear circularly
        rear = (rear + 1) % capacity;
        arr[rear] = value;

        cout << value << " added to the queue.\n";
    }

    // Dequeue — remove element from front
    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow! No elements to remove.\n";
            return;
        }

        cout << arr[front] << " removed from the queue.\n";

        // If only one element was present
        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % capacity;
        }
    }

    // Peek — show front element
    void frontElement() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Front element: " << arr[front] << endl;
    }

    // Display elements from front to rear (circularly)
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Queue elements (front → rear): ";
        int i = front;
        while (true) {
            cout << arr[i] << " ";
            if (i == rear)
                break;
            i = (i + 1) % capacity;
        }
        cout << endl;
    }
};

/*---------------------------------------------------------
    DRIVER FUNCTION — Demonstrating Circular Queue
----------------------------------------------------------*/

int main() {
    CircularQueue q(5); // Queue of size 5

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.display();

    q.dequeue();
    q.dequeue();
    q.display();

    q.enqueue(50);
    q.enqueue(60);
    q.display();  // Now circularly wraps around

    q.enqueue(70); // Overflow (queue full)

    q.frontElement();

    return 0;
}
