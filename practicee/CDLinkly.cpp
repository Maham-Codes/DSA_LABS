#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node *next;
    Node *prev;
    Node(){
        data =0;
        next = NULL;
        prev = NULL;
    }
    Node(int data){
      this->data = data;
      next = prev = NULL;
    }
};

class CDList{
    public:
     Node *head;

    CDList(){
        head = NULL;
    }
    /////////////////////
    void insertAtHead(int data){
        Node *newNode = new Node(data);
         if(head == NULL){
            head = newNode;
            head->next = head;
            head->prev = head;
            return;
         }
         Node *tail = head->prev;
         tail->next = newNode;
         newNode->prev = tail;
         newNode->next = head;
         head->prev = newNode;
          head = newNode; // update head to new node
    }

    void insertAtEnd(int data){
        Node *newNode = new Node(data);
         if(head == NULL){
            head = newNode;
            head->next = head;
            head->prev = head;
            return;
         }

         Node *tail = head->prev;
         tail->next = newNode;
         newNode->prev = tail;
         newNode->next = head;
         head->prev = newNode;
         
    }

    void insertAtLoc(int data, int loc){
           if(loc<=0){
            cout<<"Invalid location";
            return;
           }

           Node *newNode = new Node(data);
           
           if (head == NULL) {
            if (loc != 1) {
            cout << "List is empty. Only location 1 is valid." << endl;
            delete newNode;
            return;
        }}

           if(loc == 1){
            insertAtHead(data);
            return;
           }


           Node *temp = head;
           int count = 1;
           //need while loop as no ending condition
           // Move to (loc - 1)th node, but stop if we looped back to head
           while(count< loc-1 && temp->next!=head){
                temp = temp->next;
                count++;
           }

           if(count<loc-1){
            cout<<"Location out of bounds.";
            delete newNode;
            return;
           }

           newNode -> next = temp -> next;
           newNode -> prev = temp;
           if (temp->next != nullptr)
                  temp -> next -> prev = newNode;
           temp -> next  = newNode;
    }

    void deleteByVal(int data){
        
        if(head == NULL){
            cout<<"EMpty ist";
            return;
        }
        Node *curr = head;
        // Only one node case
    if (head->data == data) {
        if (head->next == head) { // Only one node
            delete head;
            head = NULL;
            return;
        }
      Node *tail = head -> prev;
        Node* temp = head;
        head = head->next;
        head->prev = tail;
        tail->next = head;
        delete temp;
        return;

        // Case 2: Deleting any other node
    do {
        if (curr->data == data) break;
        curr = curr->next;
    } while (curr != head);

    if (curr == head) { // not found
        cout << "Element not found." << endl;
        return;
    }

    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;

    delete curr;    
    }
    }

    void displayList(){
        Node *temp = head;
        do{
           cout<<temp -> data<<" -> ";
            temp = temp ->next;
        }
       while(temp !=head);
        cout<<" back to head "<<endl;
    }
    void numOfNodes(){
        Node *temp = head;
        int count = 0;
         do {
            count++;
            temp = temp->next;
        } while (temp != head);
        cout<<"Number of nodes in list = "<<count<<endl;
    }
    //////////////////////////
};

int main() {
    CDList list;
    list.insertAtEnd(10);
    list.insertAtEnd(20);
    list.insertAtEnd(30);
    list.insertAtEnd(40);

    list.displayList();

    list.insertAtLoc(25, 3);
    list.displayList();

    list.deleteByVal(10);
    list.displayList();

    list.numOfNodes();
    system("pause");
}