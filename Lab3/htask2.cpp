#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *next, *prev, *child;
    Node(int d) {
        data = d;
        next = prev = child = NULL;
    }
};

class DList {
public:
    Node* head;
    DList() { head = NULL; }

    void insertEnd(int val) {
        Node* n = new Node(val);
        if (!head) { head = n; return; }
        Node* t = head;
        while (t->next) t = t->next;
        t->next = n;
        n->prev = t;
    }

  Node* flatten(Node* h) {
    // Base case: if the list is empty, return NULL
    if (!h) return NULL;

    // 't' is used to traverse the main list from head to end
    Node* t = h;

    // Traverse each node in the main list
    while (t) {

        // If the current node has a child list
        if (t->child) {

            // Step 1: Save the current node’s next pointer 
            // (because we’ll temporarily disconnect it)
            Node* nxt = t->next;

            // Step 2: Recursively flatten the child list.
            // After this call, childHead points to the head of the flattened child list
            Node* childHead = flatten(t->child);

            // Step 3: Connect current node ‘t’ to the head of flattened child list
            t->next = childHead;
            childHead->prev = t;

            // Step 4: Remove the child pointer since it's now merged into the main list
            t->child = NULL;

            // Step 5: Move to the end of the flattened child list
            // so we can reconnect the remaining part of the main list
            Node* c = childHead;
            while (c->next) 
                c = c->next;  // move to child tail

            // Step 6: Reconnect the saved 'next' node (nxt) 
            // after the end of the child list
            if (nxt) {
                c->next = nxt;
                nxt->prev = c;
            }
        }

        // Move to the next node in the (now possibly extended) main list
        t = t->next;
    }

    // Finally, return the head of the now flattened list
    return h;
}


    void show(Node* h) {
        while (h) {
            cout << h->data << " ";
            h = h->next;
        }
        cout << endl;
    }
};

int main() {
    DList dl;
    dl.insertEnd(1);
    dl.insertEnd(2);
    dl.insertEnd(3);
    dl.insertEnd(4);

    dl.head->next->child = new Node(7);
    dl.head->next->child->next = new Node(8);
    dl.head->next->child->next->child = new Node(11);
    dl.head->next->child->next->child->next = new Node(12);
    dl.head->next->child->next->next = new Node(9);

    cout << "flattened list: ";
    Node* flat = dl.flatten(dl.head);
    dl.show(flat);
    
    system("Pause");
    return 0;
}
