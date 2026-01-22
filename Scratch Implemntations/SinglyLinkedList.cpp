#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class LinkedList {
private:
    Node* head;  // points to first node

public:
    LinkedList() {
        head = nullptr;  // initially empty
    }

    // ✅ Insert at the beginning
    void insertAtStart(int val) {
        Node* newNode = new Node();   // create new node
        newNode->data = val;
        newNode->next = head;         // link new node to old head
        head = newNode;               // move head to new node
        cout << val << " inserted at start\n";
    }

    // ✅ Insert at the end
    void insertAtEnd(int val) {
        Node* newNode = new Node();
        newNode->data = val;
        newNode->next = nullptr;      // last node always points to NULL

        if (head == nullptr) {        // if list is empty
            head = newNode;
            cout << val << " inserted as first node\n";
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr) // traverse to the last node
            temp = temp->next;

        temp->next = newNode;         // link last node to new node
        cout << val << " inserted at end\n";
    }

    // ✅ Insert at a given position (1-based index)
    void insertAtPosition(int val, int pos) {
        if (pos <= 0) {
            cout << "Invalid position!\n";
            return;
        }

        Node* newNode = new Node();
        newNode->data = val;

        if (pos == 1) {  // same as insert at start
            newNode->next = head;
            head = newNode;
            cout << val << " inserted at position " << pos << endl;
            return;
        }

        Node* temp = head;
        for (int i = 1; temp != nullptr && i < pos - 1; i++)
            temp = temp->next;

        if (temp == nullptr) {
            cout << "Position out of range!\n";
            delete newNode;
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
        cout << val << " inserted at position " << pos << endl;
    }

    // ✅ Delete a node by value
    void deleteNode(int val) {
        if (head == nullptr) {
            cout << "List is empty\n";
            return;
        }

        // if head node itself holds the value
        if (head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            cout << val << " deleted from start\n";
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr && temp->next->data != val)
            temp = temp->next;

        if (temp->next == nullptr) {
            cout << "Value not found!\n";
            return;
        }

        Node* nodeToDelete = temp->next;
        temp->next = temp->next->next;
        delete nodeToDelete;
        cout << val << " deleted from list\n";
    }

    // ✅ Display all elements
    void display() {
        if (head == nullptr) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;
        cout << "Linked List: ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    // ✅ Destructor to free memory
    ~LinkedList() {
        Node* temp = head;
        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
};

int main() {
    LinkedList list;

    list.insertAtStart(10);
    list.insertAtEnd(20);
    list.insertAtEnd(30);
    list.insertAtPosition(15, 2);
    list.display();

    list.deleteNode(20);
    list.display();

    list.deleteNode(10);
    list.display();

    return 0;
}
