#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Function to traverse and print the circular linked list
void display(Node* head) {
    if (head == nullptr) {
        cout << "List is empty\n";
        return;
    }
    Node* temp = head;
    do {
        cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != head);
    cout << "(back to head)\n";
}

// Insert node at the end
void insertEnd(Node*& head, int val) {
    Node* newNode = new Node();
    newNode->data = val;

    if (head == nullptr) {
        newNode->next = newNode; // first node points to itself
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = head; // link last node back to head
}

// Insert node at the beginning
void insertStart(Node*& head, int val) {
    Node* newNode = new Node();
    newNode->data = val;

    if (head == nullptr) {
        newNode->next = newNode;
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
    newNode->next = head;
    head = newNode; // new node becomes head
}

// Insert after a given key
void insertAfter(Node* head, int key, int val) {
    if (head == nullptr) return;

    Node* temp = head;
    do {
        if (temp->data == key) {
            Node* newNode = new Node();
            newNode->data = val;
            newNode->next = temp->next;
            temp->next = newNode;
            return;
        }
        temp = temp->next;
    } while (temp != head);

    cout << "Key not found!\n";
}

// Delete a node by value
void deleteNode(Node*& head, int key) {
    if (head == nullptr) return;

    Node *curr = head, *prev = nullptr;

    // Case 1: head node contains the key
    if (head->data == key) {
        Node* last = head;
        while (last->next != head)
            last = last->next;

        if (head->next == head) { // only one node
            delete head;
            head = nullptr;
            return;
        }

        last->next = head->next;
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    // Case 2: search for node in middle/end
    do {
        prev = curr;
        curr = curr->next;
        if (curr->data == key) {
            prev->next = curr->next;
            delete curr;
            return;
        }
    } while (curr != head);

    cout << "Key not found!\n";
}

int main() {
    Node* head = nullptr;

    insertEnd(head, 10);
    insertEnd(head, 20);
    insertEnd(head, 30);
    insertStart(head, 5);
    insertAfter(head, 20, 25);

    cout << "Circular Linked List: ";
    display(head);

    deleteNode(head, 5);
    cout << "After deleting 5: ";
    display(head);

    deleteNode(head, 25);
    cout << "After deleting 25: ";
    display(head);

    deleteNode(head, 30);
    cout << "After deleting 30: ";
    display(head);

    return 0;
}
