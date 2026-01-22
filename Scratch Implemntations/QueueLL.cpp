#include<iostream>
using namespace std;
/*-------------------------------------------
   QUEUE IMPLEMENTATION USING LINKED LIST
--------------------------------------------*/

// Node structure (can reuse same class)
class QNode {
public:
    int data;
    QNode* next;
    QNode(int val) {
        data = val;
        next = nullptr;
    }
};

// Queue class
class Queue {
private:
    QNode *front, *rear;

public:
    Queue() {
        front = rear = nullptr;
    }

    // ENQUEUE operation (add at rear)
    void enqueue(int val) {
        QNode* newNode = new QNode(val);
        if (rear == nullptr) { // empty queue
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        cout << val << " enqueued.\n";
    }

    // DEQUEUE operation (remove from front)
    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow! No elements to dequeue.\n";
            return;
        }
        QNode* temp = front;
        cout << "Dequeued: " << temp->data << endl;
        front = front->next;
        if (front == nullptr)
            rear = nullptr; // queue became empty
        delete temp;
    }

    // Peek front element
    int peek() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return -1;
        }
        return front->data;
    }

    // Check if queue is empty
    bool isEmpty() {
        return front == nullptr;
    }

    // Display queue contents
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue (front → rear): ";
        QNode* temp = front;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};
