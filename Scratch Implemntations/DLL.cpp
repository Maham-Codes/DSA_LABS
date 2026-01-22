#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int val) : data(val), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    // Insert at the beginning
    void insertAtStart(int val) {
        Node* newNode = new Node(val);
        newNode->prev = nullptr;     // explicit: new head has no previous
        newNode->next = head;        // next -> old head (could be nullptr)

        if (head != nullptr) {
            head->prev = newNode;    // old head's prev -> new node
        }
        head = newNode;              // head updated

        if (tail == nullptr) {       // list was empty before insert
            tail = newNode;
        }
    }

    // Insert at the end
    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        newNode->next = nullptr;     // explicit: new tail has no next
        newNode->prev = tail;        // prev -> old tail (could be nullptr)

        if (tail != nullptr) {
            tail->next = newNode;
        }
        tail = newNode;

        if (head == nullptr) {       // list was empty before insert
            head = newNode;
        }
    }

    // Delete from start
    void deleteFromStart() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        head = head->next;           // move head forward

        if (head != nullptr) {
            head->prev = nullptr;    // new head has no prev
        } else {
            tail = nullptr;          // list became empty
        }
        delete temp;
    }

    // Delete from end
    void deleteFromEnd() {
        if (tail == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = tail;
        tail = tail->prev;           // move tail backward

        if (tail != nullptr) {
            tail->next = nullptr;    // new tail has no next
        } else {
            head = nullptr;          // list became empty
        }
        delete temp;
    }

    // Insert before a node with given key
    void insertBefore(int key, int val) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* cur = head;
        while (cur != nullptr && cur->data != key) cur = cur->next;

        if (cur == nullptr) {
            cout << "Key not found.\n";
            return;
        }

        if (cur == head) {
            insertAtStart(val);
            return;
        }

        Node* newNode = new Node(val);
        Node* prevNode = cur->prev;

        newNode->next = cur;
        newNode->prev = prevNode;

        prevNode->next = newNode;
        cur->prev = newNode;
    }

    // Insert after a node with given key
    void insertAfter(int key, int val) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* cur = head;
        while (cur != nullptr && cur->data != key) cur = cur->next;

        if (cur == nullptr) {
            cout << "Key not found.\n";
            return;
        }

        if (cur == tail) {
            insertAtEnd(val);
            return;
        }

        Node* newNode = new Node(val);
        Node* nextNode = cur->next;

        newNode->prev = cur;
        newNode->next = nextNode;

        cur->next = newNode;
        nextNode->prev = newNode;
    }

    // Search for a key
    bool search(int key) {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data == key) return true;
            cur = cur->next;
        }
        return false;
    }

    // Count nodes
    int countNodes() {
        int cnt = 0;
        Node* cur = head;
        while (cur != nullptr) {
            cnt++;
            cur = cur->next;
        }
        return cnt;
    }

    // Display forward
    void displayForward() {
        Node* cur = head;
        if (!cur) {
            cout << "List is empty.\n";
            return;
        }
        while (cur != nullptr) {
            cout << cur->data;
            if (cur->next) cout << " <-> ";
            cur = cur->next;
        }
        cout << endl;
    }

    // Display backward
    void displayBackward() {
        Node* cur = tail;
        if (!cur) {
            cout << "List is empty.\n";
            return;
        }
        while (cur != nullptr) {
            cout << cur->data;
            if (cur->prev) cout << " <-> ";
            cur = cur->prev;
        }
        cout << endl;
    }
};

// Test Demo
int main() {
    DoublyLinkedList dll;

    dll.insertAtEnd(10);
    dll.insertAtEnd(20);
    dll.insertAtStart(5);     // new head; prev is explicitly set to nullptr inside
    dll.insertAtEnd(30);
    dll.insertAfter(20, 25);
    dll.insertBefore(10, 9);

    cout << "Forward: ";
    dll.displayForward();     // 5 <-> 9 <-> 10 <-> 20 <-> 25 <-> 30

    cout << "Backward: ";
    dll.displayBackward();    // 30 <-> 25 <-> 20 <-> 10 <-> 9 <-> 5

    cout << "Count: " << dll.countNodes() << endl; // 6
    cout << "Found 25? " << (dll.search(25) ? "Yes" : "No") << endl;

    dll.deleteFromStart();
    dll.deleteFromEnd();

    cout << "After deletions (Forward): ";
    dll.displayForward();

    return 0;
}


// ///WTHOUT A TAIL PTR

// class DoublyLinkedList {
// private:
//     Node* head;  // no tail

// public:
//     DoublyLinkedList() : head(nullptr) {}

//     void insertAtEnd(int val) {
//         Node* newNode = new Node(val);
//         if (head == nullptr) {
//             head = newNode;
//             return;
//         }
//         Node* temp = head;
//         while (temp->next != nullptr) temp = temp->next; // traverse to last
//         temp->next = newNode;
//         newNode->prev = temp;
// //newNode next is nullptr already
//     }

//     void deleteFromEnd() {
//         if (head == nullptr) {
//             cout << "List empty.\n";
//             return;
//         }
//         if (head->next == nullptr) { // only one node
//             delete head;
//             head = nullptr;
//             return;
//         }
//         Node* temp = head;
//         while (temp->next->next != nullptr) temp = temp->next; // stop before last
//         delete temp->next;
//         temp->next = nullptr;
//     }

//     // and so on...
// };



