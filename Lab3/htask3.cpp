#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int d) {
        data = d;
        next = NULL;
    }
};

class CList {
public:
    Node* head;
    CList() { head = NULL; }

    void insertEnd(int val) {
        Node* n = new Node(val);
        if (!head) {
            head = n;
            n->next = head; // make it circular
            return;
        }
        Node* t = head;
        while (t->next != head) t = t->next;
        t->next = n;
        n->next = head;
    }

    void rotateLeft(int k) {
        if (!head || k == 0) return;
        Node* t = head;
        // move k steps forward
        for (int i = 0; i < k; i++)
            t = t->next;
        head = t; // new head
    }

    void show(int cnt) { // print 'cnt' nodes avoid infinite loop
        if (!head) { cout << "empty\n"; return; }
        Node* t = head;
        for (int i = 0; i < cnt; i++) {
            cout << t->data << " ";
            t = t->next;
        }
        cout << endl;
    }
};

int main() {
    CList cl;
    cl.insertEnd(10);
    cl.insertEnd(20);
    cl.insertEnd(30);
    cl.insertEnd(40);
    cl.insertEnd(50);

    cout << "Original: ";
    cl.show(10); // print multiple cycles

    cl.rotateLeft(2);

    cout << "After Rotate Left by 2: ";
    cl.show(10);

    system("Pause");
    return 0;
}


