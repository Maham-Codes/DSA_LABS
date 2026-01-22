#include <iostream>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

// Circular Queue using Linked List
class CircularQueue {
private:
    Node* front;
    Node* rear;

public:
    CircularQueue() {
        front = rear = nullptr;
    }

    // Check if queue is empty
    bool isEmpty() {
        return front == nullptr;
    }

    // Enqueue operation
    void enqueue(int val) {
        Node* temp = new Node(val);
        if (isEmpty()) {
            front = rear = temp;
            rear->next = front; // circular link
        } else {
            rear->next = temp;
            rear = temp;
            rear->next = front; // maintain circular link
        }
        cout << val << " enqueued\n";
    }

    // Dequeue operation
    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        // Single element
        if (front == rear) {
            cout << front->data << " dequeued\n";
            delete front;
            front = rear = nullptr;
        } else {
            Node* temp = front;
            cout << temp->data << " dequeued\n";
            front = front->next;
            rear->next = front; // maintain circular link
            delete temp;
        }
    }

    // Display queue elements
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }

        Node* temp = front;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != front);
        cout << endl;
    }
};

int main() {
    CircularQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.display();

    q.dequeue();
    q.display();

    q.enqueue(40);
    q.display();

    q.dequeue();
    q.dequeue();
    q.dequeue();
    q.dequeue(); // try dequeue on empty queue

    return 0;
}
