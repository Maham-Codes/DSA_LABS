#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node *next;
    Node *prev;
    Node *child;
    Node(){
        data =0;
        next = NULL;
        prev = NULL;
    }
    Node(int data){
     this->data = data;
      next = prev = child = NULL;
    }
};

class DList{
    public:
     Node *head;

    DList(){
        head = NULL;
    }
    /////////////////////
    void insertAtHead(int data){
        Node *newNode = new Node(data);
         if(head == NULL){
            head = newNode;
            return;
         }
         newNode -> next = head;
         head -> prev = newNode;
         head = newNode;
    }

    void insertAtEnd(int data){
        Node *newNode = new Node(data);
         if(head == NULL){
            head = newNode;
            return;
         }
         Node *temp = head;
         while(temp->next != NULL){
           temp = temp->next;
         }
         temp->next = newNode;
         newNode -> prev = temp;
         
    }

    void insertAtLoc(int data, int loc){
           if(loc<=0){
            cout<<"Invalid location";
            return;
           }
           Node *newNode = new Node(data);
           if(loc == 1){
            insertAtHead(data);
            return;
           }
           Node *temp = head;
           for(int i=1; temp!=NULL && i<loc-1; i++){
                temp = temp->next;
           }
           if(temp == NULL){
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
        
        if(head -> data == data){
            Node *temp = head;
            head = head -> next;
            delete temp;
            return;
        }
        Node *prev;
        Node *curr = head;  
        
       while(curr !=NULL && curr->data != data){
        prev = curr;
        curr  = curr -> next;    
        }
        if(curr == NULL) cout<<"Element not found"<<endl;

        if (curr->next != nullptr)  //last node
        curr->next->prev = curr->prev;

    if (curr->prev != nullptr)
    curr->prev->next = curr->next;
    else
    head = curr->next; // deleted head

delete curr;
    }
    void displayList(){
        Node *temp = head;
        for(int i=0 ;  temp !=NULL; i++){
            cout<<temp -> data<<" -> ";
            temp = temp ->next;
        }
        cout<<" NULL "<<endl;
    }
    void numOfNodes(){
        Node *temp = head;
        int count = 0;
        for(int i=0 ;  temp !=NULL; i++){
            count++;
            temp = temp ->next;
        }
        cout<<"Number of nodes in list = "<<count<<endl;
    }
    //////////////////////////
  
    Node* flatten(Node *h){
        if(!h) return NULL;

        Node *t = h;
        while(t){
            if(t->child){
               Node *nxt = t->next;
               Node *childHead = flatten(t->child);
               // Step 3: Connect current node ‘t’ to the head of flattened child list
               t->next = childHead;
               childHead->prev = t;
                // Step 4: Remove the child pointer since it's now merged into the main list
                t->child = NULL;
                 // Step 5: Move to the end of the flattened child list
            // so we can reconnect the remaining part of the main list
            Node *c = childHead;
            while(c->next){
                c=c->next;
            }
           // Step 6: Reconnect the saved 'next' node (nxt) 
            // after the end of the child list
            if(nxt){
                c->next = nxt;
                nxt->prev = c;
            }
            }
              // Move to the next node in the (now possibly extended) main list
            t = t->next;
        }
        return h;
    }

    void show(Node *h){
        while(h){
            cout<<h->data<<" ";
            h = h->next; 
        }
        cout<<endl;
    }
};

int main() {
    DList dl;
    dl.insertAtEnd(1);
    dl.insertAtEnd(2);
    dl.insertAtEnd(3);
    dl.insertAtEnd(4);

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
