#include <iostream>
using namespace std;

// Node structure
struct Node {
    char data;
    Node* next;
    Node(char d) {
        data = d;
        next = nullptr;
    }
};

// Reverse characters of each word (single function)
Node* reverseWordsSingle(Node* head) {
    Node dummy('#');          // dummy node
    dummy.next = head;

    Node* prevWordEnd = &dummy;
    Node* curr = head;

    while (curr) {
        // If space, move forward
        if (curr->data == ' ') {
            prevWordEnd = curr;
            curr = curr->next;
        } 
        else {
            // Start of a word
            Node* wordStart = curr;
            Node* prev = nullptr;

            // Reverse current word
            while (curr && curr->data != ' ') {
                Node* next = curr->next;
                curr->next = prev;
                prev = curr;
                curr = next;
            }

            // Reconnect reversed word
            prevWordEnd->next = prev;
            wordStart->next = curr;
            prevWordEnd = wordStart;
        }
    }
    return dummy.next;
}

// Build linked list from string
Node* buildList(const string& s) {
    Node* head = nullptr;
    Node* tail = nullptr;

    for (char c : s) {
        Node* node = new Node(c);
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

// Print linked list as sentence
void printList(Node* head) {
    while (head) {
        cout << head->data;
        head = head->next;
    }
    cout << endl;
}

// MAIN FUNCTION
int main() {
    string sentence = "my career stack";

    // Step 1: Convert string to linked list
    Node* head = buildList(sentence);

    cout << "Original sentence:\n";
    printList(head);

    // Step 2: Reverse characters of each word
    head = reverseWordsSingle(head);

    cout << "\nAfter reversing each word:\n";
    printList(head);

    return 0;
}
