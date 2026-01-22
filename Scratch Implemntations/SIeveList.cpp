#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class SieveList {
private:
    Node* head;
public:
    SieveList(int n) {
        head = new Node(2);
        Node* curr = head;
        for (int i = 3; i <= n; i++) {
            curr->next = new Node(i);
            curr = curr->next;
        }
    }

    void sieve() {
        Node* current = head;
        while (current && current->data * current->data <= getLastValue()) {
            int p = current->data;
            Node* prev = current;
            Node* temp = current->next;

            while (temp) {
                if (temp->data % p == 0) {
                    prev->next = temp->next;  // delete multiple
                    delete temp;
                    temp = prev->next;
                } else {
                    prev = temp;
                    temp = temp->next;
                }
            }
            current = current->next;
        }
    }

    int getLastValue() {
        Node* t = head;
        while (t->next) t = t->next;
        return t->data;
    }

    void display() {
        Node* t = head;
        while (t) {
            cout << t->data << " ";
            t = t->next;
        }
        cout << endl;
    }
};

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    SieveList s(n);
    cout << "Initial list: ";
    s.display();

    s.sieve();

    cout << "Primes up to " << n << ": ";
    s.display();
}
