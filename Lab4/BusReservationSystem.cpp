#include<iostream>
#include<string>
using namespace std;

struct Passenger{
     string name;
     string priorityType;
     int luggageID;
};

/*queue for passengers seatings*/
struct QNode {
    Passenger data;
    QNode* next;
    QNode(Passenger p) : data(p), next(NULL) {}
};

class Queue {
    QNode* front; 
    QNode* rear;
public:
    Queue() { front = rear = NULL; }

    void enqueue(Passenger p) {
        QNode* n = new QNode(p);
        if (!rear) { front = rear = n; return; }
        rear->next = n;
        rear = n;
    }


    Passenger dequeue() {
        if (!front) { cout << "Queue empty\n"; exit(0); }
        QNode* t = front;
        Passenger p = t->data;
        front = front->next;
        if (!front) rear = NULL;
        delete t;
        return p;
    }

    bool empty() { return front == NULL; }

    void display() {
        QNode* t = front;
        while (t) {
            cout << " " << t->data.name << " | " 
                 << t->data.priorityType << " | Luggage:" 
                 << t->data.luggageID <<endl;
            t = t->next;
        }
        cout << "NULL\n";
    }
};
/*stack for luggage*/
struct SNode {
    int luggageID;
    SNode* next;
    SNode(int id) : luggageID(id), next(NULL) {}
};

class Stack {
    SNode* top;
public:
    Stack() { top = NULL; }

    void push(int id) {
        SNode* n = new SNode(id);
        n->next = top;
        top = n;
    }

    int pop() {
        if (!top) { cout << "Stack empty\n"; exit(0); }
        SNode* t = top;
        int id = t->luggageID;
        top = top->next;
        delete t;
        return id;
    }

    bool empty() { return top == NULL; }

    void display() {
        SNode* t = top;
        cout << "Top -> ";
        while (t) {
            cout << t->luggageID << " ";
            t = t->next;
        }
        cout << endl;
    }
};
/*bus system*/
class BusSystem {
    Queue highQ, regQ;   // seating queues
    Stack highL, regL;   // luggage stacks
public:
    void bookPassenger(string name, string priority, int lid) {
        Passenger p = {name, priority, lid};
        if (priority == "High") {
            highQ.enqueue(p);
            highL.push(lid); // high luggage last, so unloads first
        } else {
            regQ.enqueue(p);
            regL.push(lid);
        }
    }

    void displaySeats() {
        cout << "\nSeating Arrangement:\n";
        highQ.display();
        regQ.display();
    }

    void displayLuggage() {
        cout << "\nLuggage Stack (Regular bottom, High top):\n";
        regL.display();
        highL.display();
    }
};
/*main*/
int main() {
    BusSystem bus;

    bus.bookPassenger("Ali", "Regular", 101);
    bus.bookPassenger("Sara", "High", 201);
    bus.bookPassenger("Omar", "Regular", 102);
    bus.bookPassenger("Zainab", "High", 202);
    bus.bookPassenger("Bilal", "Regular", 103);
    bus.bookPassenger("Hina", "High", 203);
    bus.bookPassenger("Ahmed", "Regular", 104);
    bus.bookPassenger("Maryam", "High", 204);
    bus.bookPassenger("Usman", "Regular", 105);
    bus.bookPassenger("Fatima", "High", 205);

    bus.displaySeats();
    bus.displayLuggage();

    system("Pause");
    return 0;
}
