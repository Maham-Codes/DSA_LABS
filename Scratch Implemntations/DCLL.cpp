#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

class DCLL {
private:
    Node* head;  // Points to the first node

public:
    DCLL() {
        head = nullptr;
    }

    // Insert at the beginning
    void insertAtStart(int data) {
        Node* newNode = new Node(data);

        if (head == nullptr) {
            head = newNode;
            head->next = head;
            head->prev = head;
        } else {
            Node* tail = head->prev;

            newNode->next = head;
            newNode->prev = tail;

            tail->next = newNode;
            head->prev = newNode;

            head = newNode;
        }
    }

    // Insert at the end
    void insertAtEnd(int data) {
        Node* newNode = new Node(data);

        if (head == nullptr) {
            head = newNode;
            head->next = head;
            head->prev = head;
        } else {
            Node* tail = head->prev;

            tail->next = newNode;
            newNode->prev = tail;

            newNode->next = head;
            head->prev = newNode;
        }
    }

    // Delete from start
    void deleteFromStart() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        if (head->next == head) {
            delete head;
            head = nullptr;
        } else {
            Node* tail = head->prev;
            Node* temp = head;

            head = head->next;
            head->prev = tail;
            tail->next = head;

            delete temp;
        }
    }

    // Delete from end
    void deleteFromEnd() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        if (head->next == head) {
            delete head;
            head = nullptr;
        } else {
            Node* tail = head->prev;
            Node* newTail = tail->prev;

            newTail->next = head;
            head->prev = newTail;

            delete tail;
        }
    }

    // Display forward
    void displayForward() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }

    // Display backward
    void displayBackward() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* tail = head->prev;
        Node* temp = tail;

        do {
            cout << temp->data << " ";
            temp = temp->prev;
        } while (temp != tail);
        cout << endl;
    }
    // 7. Insert a new node *before* the node with given key
void insertBefore(int key, int data) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;
    do {
        if (temp->data == key) {
            Node* newNode = new Node(data);
            Node* prevNode = temp->prev;

            newNode->next = temp;
            newNode->prev = prevNode;

            prevNode->next = newNode;
            temp->prev = newNode;

            if (temp == head) {
                head = newNode;
            }
            return;
        }
        temp = temp->next;
    } while (temp != head);

    cout << "Key not found.\n";
}

// 8. Insert a new node *after* the node with given key
void insertAfter(int key, int data) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;
    do {
        if (temp->data == key) {
            Node* newNode = new Node(data);
            Node* nextNode = temp->next;

            newNode->next = nextNode;
            newNode->prev = temp;

            temp->next = newNode;
            nextNode->prev = newNode;
            return;
        }
        temp = temp->next;
    } while (temp != head);

    cout << "Key not found.\n";
}

// 9. Search for a key
bool search(int key) {
    if (head == nullptr) return false;

    Node* temp = head;
    do {
        if (temp->data == key) return true;
        temp = temp->next;
    } while (temp != head);

    return false;
}

// 10. Count total nodes
int countNodes() {
    if (head == nullptr) return 0;

    int count = 0;
    Node* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
}

};

// 🧪 Main function to test DCLL
int main() {
    DCLL list;

    list.insertAtEnd(10);
    list.insertAtEnd(20);
    list.insertAtStart(5);
    list.insertAtEnd(35);

    cout << "Display Forward: ";
    list.displayForward();  // 5 10 20 30

    cout << "Display Backward: ";
    list.displayBackward(); // 30 20 10 5

    list.deleteFromStart(); // Delete 5
    list.deleteFromEnd();   // Delete 30

    cout << "After Deletions (Forward): ";
    list.displayForward();  // 10 20

    cout << "After Deletions (Backward): ";
    list.displayBackward(); // 20 10
    
    list.insertBefore(10, 99);   // Insert 99 before 10
    list.insertAfter(20, 88);    // Insert 88 after 20

    cout << "Found 99? " << (list.search(99) ? "Yes" : "No") << endl;
    cout << "Total nodes: " << list.countNodes() << endl;


    return 0;
}